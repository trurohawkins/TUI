#include "textBox.h"

TextBox *textBoxes = 0;
int textBoxCapacity = 0;
int currentTextBox = -1;

TextBox *makeTextBox(TextBox *box, int width, int height, char *string) {
	if (box == 0) {
		box = calloc(1, sizeof(TextBox));
	}
	Box frame = {
		.size = {width, height},
		.border = {
			.symbol = "*",
			.fg = {255, 255, 255},
		},
		.center = {
			.symbol = " ",
		},
		.transparent = true,
	};
	box->frame = frame;
	uint8_t color[3] = {255, 255, 255};
	memcpy(box->color, color, sizeof(uint8_t) * 3);
	box->text = makeText(string, max(1, width - 4));
	fillText(box->text, string);
	return box;
}

void initTextBoxes(int num) {
	if (textBoxes) {
		free(textBoxes);
	}
	textBoxCapacity = num;
	char buff[100];
	sprintf(buff, "initalizint textBoxes to %i\n", num);
	debugWrite(buff);
	textBoxes = calloc(textBoxCapacity, sizeof(TextBox));
}

int createTextBox(int width, int height, char *string) {
	int tBox = currentTextBox + 1;
	if (tBox >= textBoxCapacity) {
		textBoxCapacity *= 2;
		char buff[100];
		sprintf(buff, "increasign text box capacity to %i for new index\n", textBoxCapacity, tBox);
		debugWrite(buff);
		TextBox *newBoxes = calloc(textBoxCapacity, sizeof(TextBox));
		memcpy(newBoxes, textBoxes, sizeof(TextBox) * (textBoxCapacity/2));
		free(textBoxes);
		textBoxes = newBoxes;
	}
	makeTextBox(&textBoxes[tBox], width, height, string);
	currentTextBox = tBox;
	return tBox;
}

/*
void fillText(TextBox *box, char *string) {
	int len = strlen(string);
	memset(box->string, 0, TEXT_BOX_STRING_LENGTH);
	if (len != 0) {
		memcpy(box->string, string, min(TEXT_BOX_STRING_LENGTH, len));
		int width = min(box->frame.size[0] - 4, len);
		int xp = 0;
		box->lines = 1;
		for (int i = 0; i < len; i++) {
			xp++;
			if (xp % width == 0 || box->string[i] == '\n') {
				if (i + 1 < len) {
					box->lines++;
					xp = 0;
				}
			}
		}
	} else {
		box->lines = 1;
	}
}
*/

void drawTextBox(TextBox *box, int posX, int posY) {
	drawBox(&box->frame, posX, posY);
	//if we have heap allocated string use that otherwise use inline string
	char *string = box->text->string ? box->text->string : box->text->inlineString;
	int len = strlen(string);
	if (len > 0) {
		int width = min(box->text->width, len);
		int startX = posX - width/2;
		int xp = startX;//posX - width/2;

		int lines = box->text->lines;// divideUp(len, width);
		// there should be some kind of centering/alignmnet logic
		int yp = posY + (lines / 2);//lines % 2 == 0 ? posY -1 : posY;
		for (int i = 0; i < len; i++) {
			if (validChar(string[i])) {
				if (xp >= 0 && yp >= 0 && xp < tapestry.width && yp < tapestry.height) {
						int pos = (yp * tapestry.width) + xp;
						Glyph *g = &tapestry.content[pos];
						memset(g->symbol, 0, 5);
						g->symbol[0] = string[i];
						g->fg.rgb[0] = box->color[0];
						g->fg.rgb[1] = box->color[1];
						g->fg.rgb[2] = box->color[2];
						xp++;
				}
			}
			if ((xp - startX) % width == 0 || string[i] == '\n') {
				xp = startX;
				yp--;
			}
		}
	}
}

void changeTextColor(TextBox *box,uint8_t r, uint8_t g, uint8_t b) {
	box->color[0] = r;
	box->color[1] = g;
	box->color[2] = b;
}

void freeTextBox(TextBox* box) {
	free(box);
}

TextBox *getTextBox(int tBox) {
	if (tBox >= 0 && tBox < textBoxCapacity) {
		return &textBoxes[tBox];
	} else {
		return 0;
	}
}

void freeTextBoxes() {
	if (textBoxes) {
		for (int i = 0; i < textBoxCapacity; i++) {
			if (textBoxes[i].text) {
				if (textBoxes[i].text->string) {
					free(textBoxes[i].text->string);
				}
				free(textBoxes[i].text);
			}
		}
		free(textBoxes);
	}
}

bool validChar(char c) {
	if (c == '\n' || c == '\r') {
		return false;
	}
	return true;
}

void drawBox(Box *box, int posX, int posY) {
	int dimX[2] = {posX - box->size[0]/2, posX + divideUp(box->size[0], 2)};
	int dimY[2] = {posY - box->size[1]/2, posY + divideUp(box->size[1], 2)};
	for (int x = dimX[0]; x < dimX[1]; x++) {
		for (int y = dimY[0]; y < dimY[1]; y++) {
			if (x >= 0 && y >= 0 && x < tapestry.width && y < tapestry.height) {
				int pos = (y * tapestry.width) + x;
				Glyph *g = &tapestry.content[pos];
				if (x == dimX[0] || y == dimY[0] || x == dimX[1]-1 || y == dimY[1]-1) {
					drawBoxPart(g, box->border, box->transparent);
				} else {
					drawBoxPart(g, box->center, box->transparent);
				}
			}
		}
	}
}

void drawBoxPart(Glyph *pos, Glyph draw, bool transparent) {
	if (!transparent) {
		*pos = draw;
	} else if (draw.symbol[0] != ' ') {
		memcpy(pos->symbol, draw.symbol, 5);
		for (int i = 0; i < 3; i++) {
			pos->fg.rgb[i] = draw.fg.rgb[i];
		}
	}
}
