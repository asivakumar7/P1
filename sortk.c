#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sort_ind;

typedef struct{
    char *text;
    char **words;
    int word_count;
    char *sort_word;
} Sentence;

static void fail(){
    exit(1);
}

static char **split_line(char *line, int *count){
    int cap=8;
    char **result = malloc(cap *sizeof(char *));
    if(!result){
	fail();
    }
    *count =0;
    char *word=strtok(line, " ");
    while(word) {
        if(*count == cap){
            cap*=2;
            result= realloc(result, cap*sizeof(char *));
            if (!result){
		fail();
	    }
        }
        result[(*count)++]=word;
        word=strtok(NULL," ");
    }
    return result;
}
static int compare_words(const Sentence *a, const Sentence *b){
    int i =0;
    while(i<a->word_count && i< b->word_count){
        int diff =strcmp(a->words[i], b->words[i]);
        if(diff != 0){
		 return diff;
	}
        i++;
    }
    return a->word_count - b->word_count;
}
static int sentence_compare(const void *x, const void *y){
    const Sentence *a=x;
    const Sentence *b= y;
    int diff=strcmp(a->sort_word, b->sort_word);
    if (diff != 0){
	 return diff;
    }
    return compare_words(a,b);
}
int main(int argc, char **argv) {
    int unique = 0;
    char *filename;
    char *endptr;
    if (argc<3 || argc>4){
	 fail();
    }
    if(argc==4){
        if(strcmp(argv[1],"-u")!=0){
		 fail();
	}
        unique= 1;
        filename=argv[2];
        sort_ind= strtol(argv[3],&endptr, 10);
    } 
    else{
        filename = argv[1];
        sort_ind= strtol(argv[2],&endptr,10);
    }
    if (*endptr!='\0' ||sort_ind==0){
	 fail();
    }
    FILE *file = fopen(filename, "r");
    if(!file){
        fail();
    }
    Sentence *sentences=NULL;
    size_t count =0;
    size_t cap = 0;
    char *line =NULL;
    size_t length=0;
    while(getline(&line,&length,file)!= -1){
        line[strcspn(line, "\n")] = '\0';
        char *original = strdup(line);
        char *working=strdup(line);
        if(!original || !working){
		 fail();
	}
        int word_count;
        char **temp_words=split_line(working,&word_count);
        int pos =sort_ind>0 ? sort_ind-1 : word_count+sort_ind;
        if(pos<0 || pos>= word_count){
            free(temp_words);
            free(original);
            free(working);
            continue;
        }
        if(count==cap){
            cap= cap ? cap*2 : 8;
            sentences=realloc(sentences, cap * sizeof(Sentence));
            if(!sentences){
		 fail();
            }
	}
        sentences[count].text = original;
        sentences[count].words = split_line(original, &sentences[count].word_count);
        sentences[count].sort_word = sentences[count].words[pos];
        count++;
        free(temp_words);
        free(working);
    }
    free(line);
    fclose(file);
    qsort(sentences,count,sizeof(Sentence),sentence_compare);
    for(size_t i = 0; i < count; i++){
        if(unique && i>0 && strcmp(sentences[i].text,sentences[i-1].text) == 0){
            continue;
	}
        printf("%s\n",sentences[i].text);
    }

    for(size_t i = 0; i<count; i++){
        free(sentences[i].words);
        free(sentences[i].text);
    }
    free(sentences);

    return 0;
}
