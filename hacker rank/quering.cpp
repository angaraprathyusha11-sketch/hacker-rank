#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<assert.h>
#define MAX_CHARACTERS 1005
#define MAX_PARAGRAPHS 5
char**** get_document(char* text);
char*** kth_paragraph(char**** document, int k);
char** kth_sentence_in_mth_paragraph(char**** document, int k, int m);
char* kth_word_in_mth_sentence_of_nth_paragraph(char**** document, int k, int m, int n);

void print_word(char* word);
void print_sentence(char** sentence);
void print_paragraph(char*** paragraph);

