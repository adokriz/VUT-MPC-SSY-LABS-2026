/*
 * field.c
 *
 *  Created on: 10. 2. 2026
 *      Author: Student
 */
#include <stdbool.h>

#define BIGA 65
#define BIGZ 90
#define SMALLA 97
#define SMALLZ 122

void fillArrayWithChars(char *field, int bottom, int top) {
	for (int i= 0; i<= top - bottom; i++)
			{
				field[i] = bottom + i;
			}
}

void generateField(bool upper, char *field) {

	if(upper) {
		fillArrayWithChars(field, BIGA, BIGZ);
	} else {
		fillArrayWithChars(field, SMALLA, SMALLZ);
	}

}

