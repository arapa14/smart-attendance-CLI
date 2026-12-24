// utils.c/h: Memisahkan fungsi input

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

int bacaInteger(const char *prompt);
void bacaString(const char *prompt, char *tujuan, size_t ukuran);
void tungguEnter(void);

#endif