#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct WordStat {
    char name[40];
    int count;
};
int count_words(char* text);
void longest_word(char* text);
void most_frequent(struct WordStat* words, int unique_count);
void vowel_density_analysis(char* text);
void analyze_text(char* text, struct WordStat** words, int* unique_count);
void display_word_stats(struct WordStat* words, int count);
void free_memory(char** text, struct WordStat** words);

int count_words(char* text) {
    int count = 0;
    int in_word = 0;
    char* ptr = text;
    
    while (*ptr != '\0') {
        if (isspace(*ptr) || ispunct(*ptr)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
        ptr++;
    }
    
    printf("\nTotal Words: %d\n", count);
    return count;
}

void longest_word(char* text) {
    char longest[100] = "";
    char current[100] = "";
    int max_len = 0;
    int curr_len = 0;
    
    char* ptr = text;
    
    while (*ptr != '\0') {
        if (isalpha(*ptr)) {
            current[curr_len++] = *ptr;
        } else {
            if (curr_len > 0) {
                current[curr_len] = '\0';
                int len = strlen(current);
                if (len > max_len) {
                    max_len = len;
                    strcpy(longest, current);
                }
                curr_len = 0;
            }
        }
        ptr++;
    }
    
    if (curr_len > 0) {
        current[curr_len] = '\0';
        int len = strlen(current);
        if (len > max_len) {
            max_len = len;
            strcpy(longest, current);
        }
    }
    
    printf("\nLongest Word: \"%s\" (Length: %d)\n", longest, max_len);
}

void most_frequent(struct WordStat* words, int unique_count) {
    if (unique_count == 0) {
        printf("\nNo words to analyze.\n");
        return;
    }
    
    struct WordStat* most_freq = words;
    struct WordStat* ptr = words + 1;
    
    for (int i = 1; i < unique_count; i++, ptr++) {
        if (ptr->count > most_freq->count) {
            most_freq = ptr;
        }
    }
    
    printf("\nMost Frequent Word: \"%s\" (Occurrences: %d)\n", 
           most_freq->name, most_freq->count);
}

void vowel_density_analysis(char* text) {
    int vowel_count = 0;
    int consonant_count = 0;
    int total_letters = 0;
    
    char* ptr = text;
    
    while (*ptr != '\0') {
        if (isalpha(*ptr)) {
            total_letters++;
            char ch = tolower(*ptr);
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                vowel_count++;
            } else {
                consonant_count++;
            }
        }
        ptr++;
    }
    
    float density = (total_letters > 0) ? 
                    ((float)vowel_count / total_letters) * 100 : 0;
    
    printf("\n=== Vowel Density Analysis ===\n");
    printf("Total Letters: %d\n", total_letters);
    printf("Vowels: %d\n", vowel_count);
    printf("Consonants: %d\n", consonant_count);
    printf("Vowel Density: %.2f%%\n", density);
    
    if (density > 45) {
        printf("Classification: High vowel density\n");
    } else if (density > 35) {
        printf("Classification: Normal vowel density\n");
    } else {
        printf("Classification: Low vowel density\n");
    }
}

void analyze_text(char* text, struct WordStat** words, int* unique_count) {
    int capacity = 50;
    *words = (struct WordStat*)malloc(capacity * sizeof(struct WordStat));
    
    if (*words == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    *unique_count = 0;
    char current_word[40];
    int word_len = 0;
    
    char* ptr = text;
    
    while (1) {
        if (isalpha(*ptr)) {
            if (word_len < 39) {
                current_word[word_len++] = tolower(*ptr);
            }
        } else {
            if (word_len > 0) {
                current_word[word_len] = '\0';
                
                int found = 0;
                struct WordStat* stat_ptr = *words;
                
                for (int i = 0; i < *unique_count; i++, stat_ptr++) {
                    if (strcmp(stat_ptr->name, current_word) == 0) {
                        stat_ptr->count++;
                        found = 1;
                        break;
                    }
                }
                
                if (!found) {
                    if (*unique_count >= capacity) {
                        capacity *= 2;
                        struct WordStat* temp = (struct WordStat*)realloc(*words, 
                                                capacity * sizeof(struct WordStat));
                        if (temp == NULL) {
                            printf("Memory reallocation failed!\n");
                            return;
                        }
                        *words = temp;
                    }
                    
                    strcpy((*words)[*unique_count].name, current_word);
                    (*words)[*unique_count].count = 1;
                    (*unique_count)++;
                }
                
                word_len = 0;
            }
        }
        
        if (*ptr == '\0') break;
        ptr++;
    }
}

void display_word_stats(struct WordStat* words, int count) {
    printf("\n=== Word Statistics ===\n");
    printf("%-30s %s\n", "Word", "Count");
    printf("----------------------------------------\n");
    
    struct WordStat* ptr = words;
    for (int i = 0; i < count && i < 20; i++, ptr++) {
        printf("%-30s %d\n", ptr->name, ptr->count);
    }
    
    if (count > 20) {
        printf("... and %d more words\n", count - 20);
    }
}

void free_memory(char** text, struct WordStat** words) {
    if (*text != NULL) {
        free(*text);
        *text = NULL;
    }
    if (*words != NULL) {
        free(*words);
        *words = NULL;
    }
}

int main() {
    printf("========================================\n");
    printf("  ADAPTIVE TEXT INTELLIGENCE TOOL\n");
    printf("========================================\n");
    printf("  Student ID: 0719325524\n");
    printf("  Custom Analysis: Vowel Density\n");
    printf("========================================\n\n");
    
    const char* sample_text = 
        "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow. "
        "When it healed, and Jem's fears of never being able to play football were assuaged, "
        "he was seldom self-conscious about his injury. His left arm was somewhat shorter than "
        "his right; when he stood or walked, the back of his hand was at right angles to his body, "
        "his thumb parallel to his thigh.";
    
    int text_size = strlen(sample_text) + 1;
    char* text = (char*)malloc(text_size * sizeof(char));
    
    if (text == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    strcpy(text, sample_text);
    
    printf("Text stored at memory address: %p\n", (void*)text);
    printf("\nAnalyzing text from 'To Kill a Mockingbird' by Harper Lee:\n");
    printf("\n\"%s\"\n", text);
    
    struct WordStat* words = NULL;
    int unique_count = 0;
    
    printf("\n=== Analysis Results ===\n");
    
    int (*count_func)(char*) = count_words;
    void (*longest_func)(char*) = longest_word;
    void (*freq_func)(struct WordStat*, int) = most_frequent;
    void (*custom_func)(char*) = vowel_density_analysis;
    
    analyze_text(text, &words, &unique_count);
    
    printf("\nWord array stored at memory address: %p\n", (void*)words);
    printf("Total unique words: %d\n", unique_count);
    
    count_func(text);
    longest_func(text);
    most_frequent(words, unique_count);
    custom_func(text);
    
    char choice;
    printf("\nDisplay all word statistics? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        display_word_stats(words, unique_count);
    }
    
    free_memory(&text, &words);
    printf("\nMemory freed successfully.\n");
    
    return 0;
}
