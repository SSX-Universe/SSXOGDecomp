#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

int textLength(const unsigned short* string); // its length
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
void formatText(unsigned short* dest, const unsigned short* format, ...);
unsigned short* getUnquotedString(int id); // the text of a string id
void USTR_asciisprintf(unsigned short* dest, const char* format, ...); // sprintf into a 16-bit buffer
void appendText(unsigned short* dest, const unsigned short* src); // adds src to the end of dest

#endif /* UTIL_BXUSTR_H */
