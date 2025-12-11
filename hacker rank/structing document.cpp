#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define MAX_CHARACTERS 1005
#define MAX_PARAGRAPHS 5

struct word {
    char* data;
};

struct sentence {
    struct word* data;
    int word_count;//denotes number of words in a sentence
};

struct paragraph {
    struct sentence* data  ;
    int sentence_count;//denotes number of sentences in a paragraph
};

struct document {
    struct paragraph* data;
    int paragraph_count;//denotes number of paragraphs in a document
};
struct document get_document(char* text) {
    struct document doc;
    doc.paragraph_count = 0;
    doc.data = malloc(MAX_PARAGRAPHS * sizeof(struct paragraph));

    int i = 0;
    while (text[i] != '\0') {

        struct paragraph para;
        para.sentence_count = 0;
        para.data = malloc(MAX_CHARACTERS * sizeof(struct sentence));

        char paragraph_buffer[MAX_CHARACTERS] = {0};
        int pi = 0;

        while (text[i] != '\n' && text[i] != '\0') {
            paragraph_buffer[pi++] = text[i++];
        }
        if (text[i] == '\n') i++;

        paragraph_buffer[pi] = '\0';

        int j = 0;
        while (paragraph_buffer[j] != '\0') {

            struct sentence sen;
            sen.word_count = 0;
            sen.data = malloc(MAX_CHARACTERS * sizeof(struct word));

            char sentence_buffer[MAX_CHARACTERS] = {0};
            int si = 0;

            while (paragraph_buffer[j] != '.' && paragraph_buffer[j] != '\0') {
                sentence_buffer[si++] = paragraph_buffer[j++];
            }
            if (paragraph_buffer[j] == '.') j++;

            sentence_buffer[si] = '\0';

            int k = 0;
            while (sentence_buffer[k] != '\0') {

                struct word w;
                char word_buffer[MAX_CHARACTERS] = {0};
                int wi = 0;

                while (sentence_buffer[k] == ' ') k++;

                while (sentence_buffer[k] != ' ' && sentence_buffer[k] != '\0') {
                    word_buffer[wi++] = sentence_buffer[k++];
                }
                word_buffer[wi] = '\0';

                w.data = malloc(strlen(word_buffer) + 1);
                strcpy(w.data, word_buffer);

                sen.data[sen.word_count++] = w;
            }

            para.data[para.sentence_count++] = sen;
        }

        doc.data[doc.paragraph_count++] = para;
    }

    return doc;
}

struct paragraph kth_paragraph(struct document doc, int k) {
    return doc.data[k - 1];
}

struct sentence kth_sentence_in_mth_paragraph(struct document doc, int k, int m) {
    return doc.data[m - 1].data[k - 1];
}

struct word kth_word_in_mth_sentence_of_nth_paragraph(struct document doc, int k, int m, int n) {
    return doc.data[n - 1].data[m - 1].data[k - 1];
}







void print_word(struct word w) {
    printf("%s", w.data);
}

void print_sentence(struct sentence sen) {
    for(int i = 0; i < sen.word_count; i++) {
        print_word(sen.data[i]);
        if (i != sen.word_count - 1) {
            printf(" ");
        }
    }
}

void print_paragraph(struct paragraph para) {
    for(int i = 0; i < para.sentence_count; i++){
        print_sentence(para.data[i]);
        printf(".");
    }
}

void print_document(struct document doc) {
    for(int i = 0; i < doc.paragraph_count; i++) {
        print_paragraph(doc.data[i]);
        if (i != doc.paragraph_count - 1)
            printf("\n");
    }
}

char* get_input_text() {	
    int paragraph_count;
    scanf("%d", &paragraph_count);

    char p[MAX_PARAGRAPHS][MAX_CHARACTERS], doc[MAX_CHARACTERS];
    memset(doc, 0, sizeof(doc));
    getchar();
    for (int i = 0; i < paragraph_count; i++) {
        scanf("%[^\n]%*c", p[i]);
        strcat(doc, p[i]);
        if (i != paragraph_count - 1)
            strcat(doc, "\n");
    }

    char* returnDoc = (char*)malloc((strlen (doc)+1) * (sizeof(char)));
    strcpy(returnDoc, doc);
    return returnDoc;
}

int main() 
{
    char* text = get_input_text();
    struct document Doc = get_document(text);

    int q;
    scanf("%d", &q);

    while (q--) {
        int type;
        scanf("%d", &type);

        if (type == 3){
            int k, m, n;
            scanf("%d %d %d", &k, &m, &n);
            struct word w = kth_word_in_mth_sentence_of_nth_paragraph(Doc, k, m, n);
            print_word(w);
        }

        else if (type == 2) {
            int k, m;
            scanf("%d %d", &k, &m);
            struct sentence sen= kth_sentence_in_mth_paragraph(Doc, k, m);
            print_sentence(sen);
        }

        else{
            int k;
            scanf("%d", &k);
            struct paragraph para = kth_paragraph(Doc, k);
            print_paragraph(para);
        }
        printf("\n");
    }     
}
