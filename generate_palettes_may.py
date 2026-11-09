import os

file_prefix = "may_"
file_suffix = ".pal"
file_directory = "graphics/object_events/palettes"
file_directory_2 = "graphics/trainers/palettes"
input_file = "may_1a.pal"

# highlight, main, shadow, darker shadow, outline
skin_tones_rgb = {
					"a": ["", "", "", "", ""],
					"b": ["245 189 133", "224 154 112", "179 112 51", "090 048 048", "098 049 000"], 
					"c": ["225 163 106", "204 136 091", "166 103 47", "090 048 048", "086 058 041"], 
					"d": ["177 126 099", "160 109 088", "123 062 038", "090 048 048", "068 046 032"], 
					"e": ["148 101 073", "117 079 062", "098 066 047", "090 048 048", "058 030 013"]
				}

skin_to_palette_index = [1, 2, 3, 4, 8]

# highlight, main, shadow, outline
hair_colors_rgb = {
					1: ["", "", "", ""], # original default values, taken from the input file
					2: ["239 223 082", "194 163 010", "160 123 010", "136 099 036"], 
					3: ["239 236 169", "191 179 089", "170 149 066", "150 132 058"], 
					4: ["104 064 045", "066 029 019", "043 018 009", "032 009 009"], 
					5: ["068 047 047", "043 019 013", "030 009 006", "023 000 000"], 
					6: ["055 055 055", "030 030 030", "020 020 020", "005 005 005"],
					7: ["234 159 060", "187 097 015", "153 077 000", "119 060 000"], 
					8: ["193 117 070", "164 067 038", "132 056 023", "103 047 033"], 
					9: ["219 217 189", "196 190 151", "152 138 084", "135 120 070"], 
					10: ["180 148 088", "134 101 064", "098 073 047", "078 063 038"],
					11: ["137 064 054", "097 030 001", "073 022 003", "063 012 000"],
					12: ["000 153 227", "000 116 172", "000 083 123", "000 064 103"],
					13: ["232 002 208", "185 000 192", "139 001 129", "102 000 086"],
					14: ["000 200 155", "000 151 075", "000 102 051", "000 088 041"],
					15: ["187 166 225", "157 128 213", "117 098 181", "065 052 109"],
					16: ["217 000 000", "168 000 000", "128 000 000", "080 000 000"],
					17: ["164 219 194", "123 196 157", "080 146 113", "070 126 093"]
				}

hair_to_palette_index = [11, 7, 10, 9]

hair_codes = list(hair_colors_rgb)
skin_tone_codes = list(skin_tones_rgb)

def open_palette_file():
	cwd = os.getcwd()
	return open(f"{cwd}/{file_directory}/{input_file}")

def read_palette_file():
	palette_file = open_palette_file()
	create_palettes(palette_file, file_directory)
	palette_file = open_palette_file()
	create_palettes(palette_file, file_directory_2)

def create_palettes(input_file, output_file_directory):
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
				output_filepath = f"{output_file_directory}/{file_prefix}{hair_codes[i]}{skin_tone_codes[j]}{file_suffix}"
				with open(output_filepath, "w") as output_file:
					write_output_file(input_file, output_file, idx, i, j)
					

def write_output_file(input_file, output_file, idx, i, j):
	color_idx = -1
	# print(f"Generating palette {hair_codes[i]}{skin_tone_codes[j]}")
	for line in input_file:
		rgb = line.split(' ')
		if len(rgb) != 3:
			output_file.write(line)
		else:
			color_idx += 1
			# print(f"color index: {color_idx}")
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
	print("Generating May palette files...\n")
	read_palette_file()
