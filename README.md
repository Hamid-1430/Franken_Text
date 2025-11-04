Franken_Text

Author: Hamidullah Nasrat

Random Sentence from *Frankenstein*

This program creates new random sentences using from the book *Frankenstein* by Mary Shelley.
The sentence are not perfect English, but they are based on real word order in the book.

.----------------------------------------------
what the program does?
In this programm we follow these steps:
1. Put the whole book text into the program as one long string.

2. change any strange or unreadable characters into spaces.

3. split the book into tokens (words).
while reading each words:
- we have the word if we have not seen it before
- we also save which words come after it in the book

4. To make a sentence:
- Pick a random word that starts with a capital letter
- Keep choosing a random word that can come next
- Stop when we reach a word that ends with ',' , '?' , or '!'

so the sentence sounds strange and funny, but they use real word pairs from the novel.
--------------------------------------------
An example of the program with commands (.\\main.exe)
![alt text](image.png)

An example of the program with debbuging:
![alt text](image-1.png)
---------------------------------------

How to Run the program
### Requirements 
- A C compiler that supports **C23** (Clang 18+ or GCC 14+)
- The 'pg84.txt' book file inside the **src/** folder

### In VS code
- Press **ctrl + Shift + B** to build the project
-  Run the **run** task to execute the program

### Command Line 
.\\main.exe   or
clang -std=c23 ./src/main.c -o franken
./franken
---------------

Question from the Assignment 

1) How can (replace_non_printable_chars_with_space()) can change the book text without input?
Because book is a global variable. The function can change it directly even with no parameters.

2. what about using (tokens) inside (generate_sentence()) without passing it in?

Answer: This is allowed because (tokens) is also global. 
It works here, but using a lot of global. It variables in big programs can cause problems later.
-----------------

what learned in this project
In this project we leared how to work with very large text, how to split a strings into words only once, how to use random choices in programing and how real languge patterns can be reused in a fun way.
---------------------------------------------

