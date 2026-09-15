#pragma once
#include <string.h>
#include "OIB.h"
#include "output.h"

typedef struct {
	int size[2];
	bool transparent;
	Glyph border;
	Glyph center;
} Box;

typedef struct {
	Box frame;
	Text *text;
	uint8_t color[3];
} TextBox;

extern TextBox *textBoxes;

TextBox *makeTextBox(TextBox *box, int width, int height, char *string);
void initTextBoxes(int num);
int createTextBox(int width, int height, char *string);
void drawTextBox(TextBox *box, int posX, int posY);
void changeTextColor(TextBox *box, uint8_t r, uint8_t g, uint8_t b);
void freeTextBox(TextBox* box);
bool validChar(char c);
void freeTextBoxes();

TextBox *getTextBox(int tBox);

void drawBoxPart(Glyph *pos, Glyph draw, bool transparent);
void drawBox(Box *box, int posX, int posY);
