import os

file_prefix = "player_back_pic_hairskin_frlg_"
file_suffix = ".pal"
file_directory = "graphics/trainers/palettes"
input_file = "player_back_pic_hairskin_frlg_1a.pal"

# highlight, shadow, dark line, darker line, iris light, iris dark
skin_tones_rgb = {
					"a": ["", "", "", "", "", ""], # original default values, taken from the input file
					"b": ["248 199 154", "220 163 116", "143 097 069", "117 079 057", "124 090 067", "091 066 040"], 
					"c": ["225 163 106", "204 138 085", "117 079 057", "098 066 047", "124 090 067", "091 066 040"], 
					"d": ["177 126 099", "151 103 083", "098 066 047", "081 054 038", "107 078 058", "068 046 032"], 
					"e": ["148 101 073", "104 070 055", "081 054 038", "072 049 034", "097 070 052", "058 030 013"]
				}

skin_to_palette_index = [2, 3, 4, 5, 13, 14]

# highlight, main, shadow
hair_colors_rgb = {
					1: ["", "", ""], # original default values, taken from the input file
					2: ["239 223 082", "194 163 010", "136 099 036"], 
					3: ["239 236 169", "191 179 089", "150 132 058"], 
					4: ["104 064 045", "060 026 017", "032 009 009"], 
					5: ["062 043 043", "035 015 010", "023 006 006"], 
					6: ["048 048 048", "030 030 030", "005 005 005"],
					7: ["234 159 060", "187 097 015", "119 060 000"], 
					8: ["193 117 070", "164 067 038", "103 047 033"], 
					9: ["219 217 189", "196 190 151", "152 138 084"], 
					10: ["180 148 088", "134 101 064", "098 073 047"],
					11: ["137 064 054", "097 030 001", "073 022 003"],
					12: ["000 153 227", "000 116 172", "000 083 123"],
					13: ["232 002 208", "185 000 192", "139 001 129"],
					14: ["000 200 155", "000 151 075", "000 102 051"],
					15: ["187 166 225", "157 128 213", "117 098 181"],
					16: ["217 000 000", "168 000 000", "128 000 000"],
					17: ["164 219 194", "123 196 157", "080 146 113"]
				}

hair_to_palette_index = [1, 7, 8]

hair_codes = list(hair_colors_rgb)
skin_tone_codes = list(skin_tones_rgb)

def open_palette_file():
	cwd = os.getcwd()
	return open(f"{cwd}/{file_directory}/{input_file}")

def read_palette_file():
	file = open_palette_file()
	create_palettes(file)


def create_palettes(input_file):
	for i in range(len(hair_codes)):
		for j in range(len(skin_tone_codes)):
			if i == 0 and j == 0:
				color_idx = -3
				for line in input_file:
					if color_idx in hair_to_palette_index:
						idx = hair_to_palette_index.index(color_idx)
						hair_colors_rgb[1][idx] = line.strip()
					elif color_idx in skin_to_palette_index:
						idx = skin_to_palette_index.index(color_idx)
						skin_tones_rgb["a"][idx] = line.strip()
					color_idx += 1
			else:
				input_file = open_palette_file()
				output_filename = f"{file_directory}/{file_prefix}{hair_codes[i]}{skin_tone_codes[j]}{file_suffix}"
				with open(output_filename, "w") as output_file:
					color_idx = -1
					# print(f"Generating palette {hair_codes[i]}{skin_tone_codes[j]}")
					for line in input_file:
						rgb = line.split(' ')
						if len(rgb) != 3:
							output_file.write(line)
						else:
							color_idx += 1
							print(f"color index: {color_idx}")
							if color_idx in hair_to_palette_index:
								idx = hair_to_palette_index.index(color_idx)
								rgb_code_to_write = hair_colors_rgb[hair_codes[i]][idx] + "\n"
								output_file.write(rgb_code_to_write)
							elif color_idx in skin_to_palette_index:
								idx = skin_to_palette_index.index(color_idx)
								rgb_code_to_write = skin_tones_rgb[skin_tone_codes[j]][idx] + "\n"
								output_file.write(rgb_code_to_write)
							else:
								output_file.write(line)

if __name__ == "__main__":
	print("Generating back pic palette files...\n")
	read_palette_file()