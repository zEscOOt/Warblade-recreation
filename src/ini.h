#pragma once
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// NEVER FUCKING INCLUDE A HPP FILE HERE
// IT BREAKS EVERYTHING!!!!

typedef struct config
{
	int WIDTH;
	int HEIGHT;
	int AUDIO;
	int DIFFICULTY;
	int FULLSCREEN;
	int HIGHLIGHT;
} config;

inline void loadConfig(const char* path, config* config) {

	// DEFAULT CONFIG VALUES //
	config->WIDTH = 960;
	config->HEIGHT = 540;
	config->AUDIO = 8;
	config->DIFFICULTY = 1;
	config->FULLSCREEN = 0;
	config->HIGHLIGHT = 1;

	FILE* file = fopen("./config.ini", "r");

	if (file == NULL) { return; }

	char buffer[256];

	while (fgets(buffer, sizeof(buffer), file)) {
		char* seperator = strchr(buffer, '=');

		if (seperator == NULL) { continue; }

		*seperator = '\0';

		char* key = buffer;
		char* value = seperator + 1;

		int num = atoi(value);

		if (strcmp(key, "WIDTH") == 0) {
			config->WIDTH = num;
		}
		else if (strcmp(key, "HEIGHT") == 0) {
			config->HEIGHT = num;
		}
		else if (strcmp(key, "AUDIO") == 0) {
			config->AUDIO = num;
		}
		else if (strcmp(key, "DIFFICULTY") == 0) {
			config->DIFFICULTY = num;
		}
		else if (strcmp(key, "FULLSCREEN") == 0) {
			config->FULLSCREEN = num;
		}
		else if (strcmp(key, "HIGHLIGHT") == 0) {
			config->HIGHLIGHT = num;
		}
	}
	fclose(file);
}

// This should work in both windows and unix systems. (hopefully)
// NOTE: This needs to be switched away from strcat_s for portability.
// strcat_s is a Microsoft-specific extension from the C Runtime, not standard
// C. It is therefore unavailable (or behaves differently) on Unix-like systems
// and with compilers that do not provide Microsoft extensions, preventing this
// file from compiling consistently outside of Windows.
//
// Replacement should also preserve the current buffer bounds: appending must
// stop before the fixed 256-byte destination is full and must always leave room
// for the terminating null character.
inline void iniSave(int W, int H, int AUD, int DIFF, int FULL, int HIGH) {
	FILE* path = fopen("./config.ini", "wb");

	if (path != NULL) {
		char fileBuffer[256];
		snprintf(fileBuffer, sizeof(fileBuffer),
			"WIDTH=%d\nHEIGHT=%d\nAUDIO=%d\nDIFFICULTY=%d\nFULLSCREEN=%d\nHIGHLIGHT=%d\n",
			W, H, AUD, DIFF, FULL, HIGH);

		fwrite(fileBuffer, 1, strlen(fileBuffer), path);
		fclose(path);
	}
}

inline void appendBuffer(char* buffer, char c) {
	if (!iscntrl(c)) {
		size_t length = strlen(buffer);

		if (length < 255) {
			buffer[length] = c;
			buffer[length + 1] = '\0';
		}
	}
}