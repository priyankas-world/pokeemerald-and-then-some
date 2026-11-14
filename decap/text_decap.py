import re
import json
from pathlib import Path
import hashlib
import os
import argparse

DECAP_CONFIG_PATH = "include/config/decap.h"        
TEXT_DECAP_LINE_REGEX = r"#define TEXT_DECAP\s+(\w+)"
CAPS_IGNORE_BRACKETS_REGEX = r"[A-Z'é]{2,}(?=(?:[^}]*{[^{]*})*[^{}]*$)"
MAPS_DIR = "data/maps"
TEXT_DIR = "data/text"
SCRIPTS_DIR = "data/scripts"
EVENT_SCRIPTS_PATH = "data/event_scripts.s"
REGION_MAP_SEC_PATH = "src/data/region_map/region_map_sections.json"
SAVED_HEX_DIGESTS_PATH = "decap/changes/saved_hex_digests.json"
ACRONYMS_PATH = "decap/acronyms.json"
PHRASE_EXCEPTIONS_PATH = "decap/phrase_exceptions.txt"
DECAP_EXCEPTIONS_PATH = "decap/decap_exceptions.json"
EXCLUDED_LINES_PATH = "decap/excluded_lines.json"
DECAPPED_WORDS_PATH = "decap/changes/decapped_words.json"
TRUE_FLAG = "TRUE"
MAP_SEC = "map_sections"
NAME = "name"

class Config:
    def __init__(self, config_file_name, dry_run):
        self.config_file_name = config_file_name
        self.dry_run = dry_run
        self.UpdateTextDecapFlagIfNecessary()
        

    def UpdateTextDecapFlagIfNecessary(self):
        try:
            with open(self.config_file_name, 'r+') as config_file:
                lines = config_file.readlines()
                modified = False
                for i, line in enumerate(lines):
                    text_decap_line = re.search(TEXT_DECAP_LINE_REGEX, line)
                    if text_decap_line:
                        if text_decap_line.group(1) != TRUE_FLAG and not self.dry_run:
                            line = line.replace(text_decap_line.group(1), TRUE_FLAG)
                            lines[i] = line
                            modified = True
                if modified:
                    config_file.seek(0)
                    config_file.truncate()
                    config_file.writelines(lines)
                    print(f"TEXT_DECAP set to {TRUE_FLAG}")
                else:
                    print(f"TEXT_DECAP is already {TRUE_FLAG}")
        except FileNotFoundError:
            raise Exception(f"File {self.config_file_name} could not be found.")


class Decap:
    def __init__(self, dry_run):
        self.acronyms = {}
        self.decap_exceptions = {}
        self.saved_hex_digests = {}
        self.region_map_sec = {}
        self.decapped_words = {}
        self.dry_run = dry_run
        self.excluded_lines = {}
        self.phrase_exceptions = []

    def Run(self):
        try:
            with open(SAVED_HEX_DIGESTS_PATH, 'r') as json_saved_hex_digests:
                self.saved_hex_digests = json.load(json_saved_hex_digests)
        except FileNotFoundError:
            print("No saved hex digests")
            pass

        if self.dry_run:
            print("Dry run - No changes will be saved")
        else:
            print("Decap enabled")

        try:
            with open(ACRONYMS_PATH, 'r') as acronyms:
                self.acronyms = json.load(acronyms)
        except FileNotFoundError:
            print("Could not load acronyms")
            pass

        try:
            with open(PHRASE_EXCEPTIONS_PATH, 'r') as phrase_exceptions:
                self.phrase_exceptions = phrase_exceptions.read().splitlines()
        except FileNotFoundError:
            print("Could not load phrase exceptions")
            pass

        try:
            with open(DECAP_EXCEPTIONS_PATH, 'r') as json_decap_exceptions:
                self.decap_exceptions = json.load(json_decap_exceptions)
        except FileNotFoundError:
            print("Could not load decap exceptions")
            pass

        try:
            with open(EXCLUDED_LINES_PATH, 'r') as json_excluded_lines:
                self.excluded_lines = json.load(json_excluded_lines)
        except FileNotFoundError:
            print("Could not load excluded lines")
            pass

        inc_s_file_paths = self.CheckForFilesToDecap()
        decap_region_map_sec_headers = self.CheckRegionMapSecHeaders()
        if not inc_s_file_paths and not decap_region_map_sec_headers:
            print("No files to decap. Exiting...")
            return
        self.RunDecapAndSave(inc_s_file_paths, decap_region_map_sec_headers)
    

    def CheckForFilesToDecap(self):
        print("Checking for .inc and .s files that need to be decapped")
        inc_s_file_paths_to_decap = set()
        for subdir in Path(MAPS_DIR).glob('*/'):
            path_to_file = f"{subdir}/scripts.inc"
            if Path(path_to_file).exists():
                with open(path_to_file, 'rb') as buffer:
                    self.CompareDigestsAndUpdatePaths(buffer, path_to_file, inc_s_file_paths_to_decap)

        for file_name in Path(TEXT_DIR).glob('*inc'):
            with open(file_name, 'rb') as buffer:
                self.CompareDigestsAndUpdatePaths(buffer, file_name, inc_s_file_paths_to_decap)

        try:
            with open(EVENT_SCRIPTS_PATH, 'rb') as buffer:
                self.CompareDigestsAndUpdatePaths(buffer, EVENT_SCRIPTS_PATH, inc_s_file_paths_to_decap)
        except FileNotFoundError:
            print(f"Event Scripts file not found at {EVENT_SCRIPTS_PATH}\nContinuing to decap other files")

        for file_name in Path(SCRIPTS_DIR).glob('*inc'):
            with open(file_name, 'rb') as buffer:
                self.CompareDigestsAndUpdatePaths(buffer, file_name, inc_s_file_paths_to_decap)

        return inc_s_file_paths_to_decap

    def CheckRegionMapSecHeaders(self):
        try:
            with open(REGION_MAP_SEC_PATH, 'r') as json_region_map_sec:
                if not self.DigestIsUpToDate(json_region_map_sec.buffer, REGION_MAP_SEC_PATH):
                    json_region_map_sec.seek(0)
                    self.region_map_sec = json.load(json_region_map_sec)
                    return True
                return False
        except FileNotFoundError:
            print(f"Region Map Sections file not found at {REGION_MAP_SEC_PATH}\nContinuing to decap other files")
            return False


    def CompareDigestsAndUpdatePaths(self, file, path_to_file, file_paths):
        if not self.DigestIsUpToDate(file, path_to_file):
            file_paths.add(path_to_file)

    def DigestIsUpToDate(self, file, path_to_file):
        if str(path_to_file) not in self.saved_hex_digests:
            return False
        readable = file.read()
        curr_hex_digits = hashlib.md5(readable).hexdigest()
        if self.saved_hex_digests[str(path_to_file)] != curr_hex_digits:
            self.saved_hex_digests[str(path_to_file)] = curr_hex_digits
            return False
        return True

    def UpdateDigest(self, file, path):
        readable = file.read()
        hex_digits = hashlib.md5(readable).hexdigest()
        self.saved_hex_digests[str(path)] = hex_digits

    def RunDecapAndSave(self, inc_s_file_paths, decap_region_map_sec_headers):
        print(f"Begin decap process")
        for path in inc_s_file_paths:
            self.DecapTextFromFile(path_to_file=path)
        if decap_region_map_sec_headers:
            self.DecapRegionMapSecHeaders()
        digests_to_save = self.saved_hex_digests
        if Path(SAVED_HEX_DIGESTS_PATH).exists():
            with open(SAVED_HEX_DIGESTS_PATH, 'r') as json_saved_hex_digests:
                digests_to_save = json.load(json_saved_hex_digests)
                digests_to_save.update(self.saved_hex_digests)
        with open(SAVED_HEX_DIGESTS_PATH, 'w') as json_saved_hex_digests:
            json.dump(digests_to_save, json_saved_hex_digests, indent=4)
        
        words_to_save = self.decapped_words
        if Path(DECAPPED_WORDS_PATH).exists():
            if self.decapped_words:
                with open(DECAPPED_WORDS_PATH, 'r', encoding="Latin1") as json_decapped_words:
                    words_to_save = json.load(json_decapped_words)
                    words_to_save.update(self.decapped_words)
        if self.dry_run:
            print(f"Words to save: {[(k, v) for k, v in words_to_save.items()]}")
        else:
            with open(DECAPPED_WORDS_PATH, 'w', encoding="Latin1") as json_decapped_words:
                json.dump(words_to_save, json_decapped_words, indent=4)

    def DecapRegionMapSecHeaders(self):
        modified = False
        for i, mapsec in enumerate(self.region_map_sec[MAP_SEC]):
            if "name" not in mapsec:
                continue
            words = re.findall(CAPS_IGNORE_BRACKETS_REGEX, mapsec[NAME])
            new_name = mapsec[NAME]
            for w in words:
                new_name = new_name.replace(w, w.capitalize())
                if self.dry_run:
                    print(f"Replaced {w} with {w.capitalize()}")
            mapsec[NAME] = new_name
            self.region_map_sec[MAP_SEC][i] = mapsec
            modified = True
        if modified:
            if not self.dry_run:
                print("Updating region map section headers...")
                with open(REGION_MAP_SEC_PATH, 'r+') as json_region_map_sec:
                    json_region_map_sec.seek(0)
                    json_region_map_sec.truncate()
                    json.dump(self.region_map_sec, json_region_map_sec, indent=2)
                    json_region_map_sec.seek(0)
                    self.UpdateDigest(json_region_map_sec.buffer, REGION_MAP_SEC_PATH)
            else:
                print(f"Updated region map section headers: {[m[NAME] for m in self.region_map_sec[MAP_SEC].values()]}")

    def DecapTextFromFile(self, path_to_file):
        with open(path_to_file, 'r+') as f:
            lines = f.readlines()
            file_was_modified = False
            for i, line in enumerate(lines):
                line_was_modified = False
                if re.match(r"\s+\.string\s", line):
                    if self.excluded_lines and str(path_to_file) in self.excluded_lines:
                        if (i+1) in self.excluded_lines[str(path_to_file)]:
                            continue
                    for phrase in self.phrase_exceptions:
                        if phrase in line:
                            capitalized = phrase.capitalize()
                            line = line.replace(phrase, capitalized)
                            if self.dry_run:
                                print(f"replaced {phrase} with {capitalized}")
                            line_was_modified = True
                            lines[i] = line
                    uppercase = re.findall(CAPS_IGNORE_BRACKETS_REGEX, line)
                    for word in uppercase:
                        if len(word) >= 2 and len(word) <= 4:
                            key = str(len(word))
                            if self.acronyms and word in self.acronyms[key]:
                                continue
                        repl = ""
                        if self.decap_exceptions and word in self.decap_exceptions:
                            repl = self.decap_exceptions[word]
                        else:
                            repl = word.capitalize()
                        line = line.replace(word, repl)
                        if self.dry_run:
                            print(f"Replaced {word} with {repl}")
                        line_was_modified = True
                        self.decapped_words[repl] = word
                    if line_was_modified:
                        lines[i] = line
                        file_was_modified = line_was_modified
                if self.dry_run and line_was_modified:
                    print(f"Modified line {i} of {path_to_file}\n{line}")
            if file_was_modified and not self.dry_run:
                f.seek(0)
                f.truncate()
                f.writelines(lines)
                f.seek(0)
                self.UpdateDigest(f.buffer, path_to_file)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dry-run", action="store_true", help="See the output before overwriting files.")
    args = parser.parse_args()
    if not os.path.exists("Makefile"):
        print("Please run this script from the project's root folder.")
        quit()
    Config(DECAP_CONFIG_PATH, args.dry_run)
    decap = Decap(args.dry_run)
    decap.Run()
    print("Done.")
    if args.dry_run:
        print("This was a dry run. To save the results, rerun the script without the --dry-run flag.")
    

if __name__ == '__main__':
    main()