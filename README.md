# Spell Corrector in C++

Final pair project for the **Programming I (PRO1)** course at UPC, completed in the Q2 term of the 2024-25 academic year.

A command-line spell corrector. It loads a dictionary of words with their frequencies, reads a plain text file, fixes the misspelled words and writes the corrected text to a new file, plus a log of every change made.

## How it works

- **Dictionary:** the (word, frequency) pairs are read from a file, sorted, and stored in a balanced binary search tree (BST), so lookups are fast.
- **Correction:** a word that is not in the dictionary is replaced by the most frequent dictionary word at edit distance 1, trying these four edits at every position:
  - inserting a letter,
  - deleting a letter,
  - replacing a letter,
  - swapping two adjacent letters.
- The search stops early once it finds a word with the highest frequency in the whole dictionary.
- Words with no candidate in the dictionary are left unchanged.
- A trailing punctuation mark (`. , ! ? ;`) is kept after the corrected word.

## Build and run

```bash
make
./program.exe dictionary.txt input.txt output.txt log.txt
```

Without arguments, the program uses `diccionari_freq1.txt`, `sample1.inp`, `sample1.out` and `registre1.log`. The Makefile compiles with `g++ -std=c++11 -Wall -Wextra -Werror`, and `make clean` removes the build files.

## File formats

- **Dictionary:** one `word frequency` pair per line, separated by a space. Repeated words are ignored.
- **Input:** plain text, read line by line. Words are separated by spaces.
- **Output:** the corrected text, with one space between words.
- **Log:** one line per correction, in the format `original -> corrected`.

## Example

Dictionary (`dictionary.txt`):

```
the 500
quick 10
fox 20
are 80
```

Input (`input.txt`):

```
the qick fox.
xyzzy ar
```

Output (`output.txt`):

```
the quick fox.
xyzzy are
```

Log (`log.txt`):

```
qick -> quick
ar -> are
```

Error messages and code comments are in Catalan. If the dictionary file cannot be opened, the program prints an error and stops.

## Code structure

| File | Description |
|---|---|
| `ParFreq.hpp/.cpp` | A (word, frequency) pair |
| `BST.hpp/.cpp` | Generic binary search tree, built balanced from a sorted vector |
| `Diccionari.hpp/.cpp` | The dictionary: reads the file and wraps the BST |
| `Corrector.hpp/.cpp` | Generates candidate corrections and processes the text |
| `program.cpp` | Reads the arguments and runs the corrector |

## Known limitations

- Only corrections at edit distance 1 are found.
- The dictionary is case-sensitive, and the candidates are generated with lowercase letters only.
- Only one trailing punctuation mark per word is handled, and other symbols are treated as part of the word.
- The original spacing of the text is not preserved, because words are rejoined with single spaces.
- The log file is overwritten on every run.
- `Makefile` test targets expect sample files (`sample*.inp`, `sample*.cor`, `registre*.cor`) that are not included in this repository.

## Author

Adrián Centeno Castro (developed in pairs)
