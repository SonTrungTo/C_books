# Tests for exercise 1-17

Exercise 1-17 asks for a program that prints all input lines that are longer
than 80 characters.

Run the tests from the book folder:

    bash tools/check.sh ch1/ex_1_17

`check.sh` feeds each `NAME.in` to the program's standard input and compares
its standard output with `NAME.expected`, byte for byte.

## What the program must print

Every line longer than 80 characters, exactly as it was read, in input order.
Nothing else: no lengths, no labels, no extra blank lines.

- **The `'\n'` doesn't count.** A line of 80 characters fits an 80-column
  screen, so it isn't printed; a line of 81 is. This differs from 1-16, where
  the printed length counted the `'\n'` the way `getline` does.
- **The whole line is printed, however long.** A line of 2,500 characters
  prints all 2,500, then its `'\n'`. No expected output depends on `MAXLINE`.
- **A line is printed exactly as it was read.** If the last line has no
  `'\n'`, its copy has none either. It still has as many characters: 81
  characters at end of file are longer than 80.
- **Empty input prints nothing**, and so does input without a long line.

## The tests

| Test | Input | Expected output | What it checks |
|---|---|---|---|
| `01_basic` | `hello`, 100 `a`s, `ok`, 90 `b`s, `bye` | 100 `a`s, then 90 `b`s | only the long lines, in order, each with its `'\n'` |
| `02_no_long_lines` | `hello`, `world` | nothing | short lines are not printed |
| `03_empty_input` | nothing | nothing | no input, no output |
| `04_blank_lines` | two empty lines, 85 `c`s, an empty line | 85 `c`s | a blank line is a short line, not the end of the input |
| `05_exactly_80` | 80 `d`s and `'\n'` | nothing | 80 is not longer than 80, and the `'\n'` doesn't count |
| `06_exactly_81` | 81 `e`s and `'\n'` | 81 `e`s and `'\n'` | the shortest line that is printed |
| `07_no_final_newline` | `hi`, then 81 `f`s with no `'\n'` | 81 `f`s with no `'\n'` | the last line can end at end of file, and it still has 81 characters |
| `08_one_past_buffer` | 999 `g`s and `'\n'` | 999 `g`s and `'\n'` | the book's buffer (`MAXLINE` 1000) holds 999 characters, so the `'\n'` is the first one that doesn't fit; it is printed anyway |
| `09_long_line` | `before`, 2,500 `x`s, `after` | 2,500 `x`s and `'\n'` | the whole line, far past any buffer |
| `10_long_line_no_newline` | `short`, then 1,200 `w`s, no `'\n'` | 1,200 `w`s, no `'\n'` | a long line can end at end of file too |

Each long line uses its own letter, so if the wrong line gets printed, the
diff shows which one.

## Changing these files

- Tests 07 and 10 end without a newline on purpose, in both the `.in` and
  the `.expected` file. Some editors add one when saving (vim does by
  default), which breaks the test. Create or change these files with
  `printf`, not an editor.
- Three `.expected` files are empty on purpose (02, 03 and 05): the program
  must print nothing. Don't delete them: without one, `check.sh` fails the
  test with "no NAME.expected file".
- The long inputs were made like this:

      printf '%2500s' '' | tr ' ' x     # 2,500 x's, no newline

- The expected outputs come from the rules above. `awk 'length > 80' NAME.in`
  applies the same rule and reproduces them, except that awk adds a `'\n'` to
  a last line that lacks one, so for 07 and 10 it prints one byte more.
- Only test 05 depends on not counting the `'\n'`. To count it the way
  `getline` does, test 05 must print its line:

      cp 05_exactly_80.in 05_exactly_80.expected
