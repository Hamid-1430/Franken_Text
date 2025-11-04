//--------------------------------------------------------//
//------------ 62712 Basic C Programming------------------//
//Assignment Franken Text — random sentences from Frankenstein (Shelley)//

// Hamidullah Nasrat  s185229 

#include <ctype.h>                                // tools to check letters
#include <stddef.h>                               // common size types
#include <stdio.h>                                // printing to the screen
#include <stdlib.h>                               // random numbers and exit()
#include <string.h>                              // working with strings (word)
#include <time.h>                               // time for better random numbers
#include <stdbool.h>                            // true/false type

#define MAX_WORD_COUNT 15000                     // The maximum different words we can keep at most
#define MAX_SUCCESSOR_COUNT (MAX_WORD_COUNT / 2)  // How many "next words" we can keep for each word (half of the above)

// This puts the whole book text inside our program as one big string.
// change "pg84.txt" to the file name if needed.
char book[] = {
#embed "pg84.txt"   /// Stores the content of the file as an array of chars.
  , '\0'};          /// Makes `book` a string or end of string marker


/// Array of tokens registered so far. No duplicates are allowed. this arry will hold pointers to each different word we see.
char *tokens[MAX_WORD_COUNT];
// How many different words we have so far
size_t tokens_size = 0;       

/// Successor table: succs[x] are successors of tokens[x]. 
// For each word, we remember which words can come next.
// Examle: for the word "the", next words could be "man", "house", ....
char *succs[MAX_WORD_COUNT][MAX_SUCCESSOR_COUNT]; // for each word, how many "next words" it has.
size_t succs_sizes[MAX_WORD_COUNT];      

/// Overwrite non-printable chars in `book` with a space.
// Turn weird characters in the book to split into spaces (so the text is cleaner to split into words.)
void replace_non_printable_chars_with_space() {

  //-------- YOUR CODE HERE-------------//
  for (size_t i = 0; book[i] != '\0'; ++i) { // Look at every character in the book until we hit the end '\0' .
    unsigned char c = (unsigned char)book[i];
    // If the character is not printable one, change it to a space.
    if (c < 32 || c > 126) book[i] = ' '; // keep ASCII printables, others -> space
  }
}

/// Return the token id (add if new)
// Find the number (id) of a word
// If it's a new word, add it and give it a new id
size_t token_id(char *token) {            // Look through all words we already know.
  size_t id;
  for (id = 0; id < tokens_size; ++id) {
    if (strcmp(tokens[id], token) == 0) return id;  // If we find the same words, return its id.
  }
  tokens[id] = token;     // If it's new, store it at the end,
  ++tokens_size;          // increment the list size.
  return id;              // Return the new id
}

/// Append `succ` to successors of `token` Or Remember that 'succ' can come after 'token'
void append_to_succs(char *token, char *succ) {    
  auto next_empty_index_ptr = &succs_sizes[token_id(token)];    // where to put the next token (or the next word)
  if (*next_empty_index_ptr >= MAX_SUCCESSOR_COUNT) { 
    printf("Successor array full.");                          // if list is ful, stop the program with a message
    exit(EXIT_FAILURE);
  }

  // put the successor word into the list and count it.
  succs[token_id(token)][(*next_empty_index_ptr)++] = succ;
}

/// Tokenize `str` and fill tokens + succs
void tokenize_and_fill_succs(char *delimiters, char *str) {

  //------------- YOUR CODE HERE -----------------//

  char *prev = NULL;                            // the previous token (starts as nothing)
  char *tok = strtok(str, delimiters);         // Get the first token, spliting by spaces/newline/tabs.
  while (tok != NULL) {                       // Keep going while we still get words.
    token_id(tok);                           // Make sure this word is in our token table (no duplicates)
    if (prev) append_to_succs(prev, tok);   // If there was a previous word, remember that this word can follow it
    prev = tok;                            // Move "prev" forward, to this word
    tok = strtok(NULL, delimiters);       // Get the next word.
  }
}

/// Last character of a string (give back the last character of a string)
char last_char(char *str) {
  // YOUR CODE HERE
  size_t len = strlen(str);               //If the string is empty, say there is no last character.
  return len ? str[len - 1] : '\0';
}

/// Token ends a sentence? ( Tell us if a token ends a sentence (ends "!", "?" or ".")).
bool token_ends_a_sentence(char *token) {

  //----------------------------- YOUR CODE HERE ----------------//

  char c = last_char(token);
  return c == '!' || c == '?' || c == '.';
}

/// Random token id that starts with a capital letter
// Pick a random word that starts with a capital letter.
// that makes a nice sentence start.
size_t random_token_id_that_starts_a_sentence() {

  //----------------------------- YOUR CODE HERE  ----------------//

  if (tokens_size == 0) return 0;                  // If there are no word, just return 0 to be safe.

  // Keep picking random words until we find one that starts with a capital.
  for (;;) {                                     
    size_t id = (size_t)(rand() % (int)tokens_size);
    if (isupper((unsigned char)tokens[id][0])) return id;
  }
}

/// Generate a random sentence (space-separated tokens) until .,!,?
// or make one random sentece and put it in 'sentence'
char *generate_sentence(char *sentence, size_t sentence_size) {
  size_t current_token_id = random_token_id_that_starts_a_sentence();  // pick a string word that begins with a capital letter.
  auto token = tokens[current_token_id];                              // Get the text of that token

  sentence[0] = '\0';                                                // Start with an empty sentece.
  strcat(sentence, token);                                           //Add the first word
  if (token_ends_a_sentence(token)) return sentence;                 // If this word already ends with. ! or ?, we are done.

  size_t sentence_len_next;                                         // We will track how long the next sentence would be if we add a word.
  do {                                                              // Keep adding words while there is space and we haven't ended the sentence.
    // ---------------------------- YOUR CODE HERE ------------------//

    size_t sc = succs_sizes[current_token_id];                      // How many possible next words does
    if (sc == 0) break;                                             // If there are none, we must stop.
    size_t pick = (size_t)(rand() % (int)sc);                      // Pick one of those next words at random
    char *next_tok = succs[current_token_id][pick];                
   
    // Check if there is enough room to add: space + next token (word)
    sentence_len_next = strlen(sentence) + 1 + strlen(next_tok);
    if (sentence_len_next >= sentence_size - 1) break;

   // Add a space and then the next word to the sentence.
    strcat(sentence, " ");
    strcat(sentence, next_tok);

   
    current_token_id = token_id(next_tok);                   // Move to that next word.
    if (token_ends_a_sentence(next_tok)) break;               // If that word ends with . ! or ?, stop the sentence.
  } while (sentence_len_next < sentence_size - 1);

  return sentence;                                           // Return the finiched sentence. 
}

int main() {
  replace_non_printable_chars_with_space();               // Clean the book text (replace weird chars with spaces)

  // Split on whitespace. (Punctuation is kept attached to words,
  // so "ruin!" and "ruin" are different tokens.)
  char *delimiters = (char *)" \n\r\t";               // We split words when we see space, new line, return, or tab.
  tokenize_and_fill_succs(delimiters, book);          // Make the word list and the “what can come next” lists.

  char sentence[1000];                                // A place to store the sentence we build.
  srand((unsigned)time(NULL));                       // be random on each run

  // Keep generating until we hit a question…
  do {
    generate_sentence(sentence, sizeof sentence);
  } while (last_char(sentence) != '?');

  puts(sentence);                                     // Print that sentence.

  puts("");                                          // Print an empty line for spacing.

  //Now keep making sentences until we get one that ends with an exclamation.
  do {
    generate_sentence(sentence, sizeof sentence);
  } while (last_char(sentence) != '!');
  puts(sentence);                                  // Print that sentence
 
}
