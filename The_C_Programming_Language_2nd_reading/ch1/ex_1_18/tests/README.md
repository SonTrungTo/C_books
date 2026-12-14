# Tests for exercise 1-18

Exercise 1-18 asks for a program that removes trailing blanks and tabs from
each line of input, and deletes entirely blank lines.

Run the tests from the book folder:

    make ex_1_18

It runs `tools/check.sh`, which feeds each `NAME.in` to the program's
standard input and compares its standard output with `NAME.expected`, byte
for byte. A failed test shows its diff the way `cat -A` prints text: a tab is
`^I` and each line ends in `$`, so blanks left before a `$` are visible. To
see an input the same way:

    cat -A ch1/ex_1_18/tests/02_trailing_tabs.in

## What the program must print

Each input line minus its trailing blanks and tabs, unless nothing is left.

- **Trailing means after the line's last other character.** That run of
  blanks and tabs goes, however long it is and in whatever order blanks and
  tabs come. The `'\n'` stays.
- **Nothing else changes.** Blanks and tabs at the start of a line or between
  words stay exactly as they were, and so does every other character.
- **A line with nothing left is deleted, `'\n'` and all.** That is what
  "entirely blank" means here: an empty line, or a line of only blanks and
  tabs.
- **The program removes; it never adds.** If the last line has no `'\n'`, it
  is trimmed all the same and printed without one.
- **Lines can be any length.** A line of 2,500 characters is printed whole.
  Blanks and tabs are trailing only where the line really ends, not where a
  buffer happens to fill up. No expected output depends on `MAXLINE`.
- **Empty input prints nothing.**

## The tests

In the table, `·` is a blank and `→` is a tab. Commas separate lines, and
every line ends with `'\n'` unless the table says otherwise.

| Test | Input | Expected output | What it checks |
|---|---|---|---|
| `01_basic` | `alibaba` + 59 `·` | `alibaba` | the basic job: the blanks go, the `'\n'` stays |
| `02_trailing_tabs` | `tabs→→`, `mixed·→·→` | `tabs`, `mixed` | tabs go too, in any mix with blanks |
| `03_inner_blanks_kept` | `→··indented→and··spaced·→` | `→··indented→and··spaced` | only the end of the line is trimmed, not the start or the middle |
| `04_empty_lines` | empty, `first`, empty, empty, `second`, empty | `first`, `second` | empty lines are deleted: first, middle and last |
| `05_only_blanks_and_tabs` | `top`, `···`, `→→`, `·→·`, `bottom` | `top`, `bottom` | a line of only blanks and tabs is deleted, not printed as an empty line |
| `06_empty_input` | nothing | nothing | no input, no output |
| `07_no_final_newline` | `hi`, `end·→·` with no `'\n'` | `hi`, `end` with no `'\n'` | the last line can end at end of file: it is still trimmed, and no `'\n'` is added |
| `08_long_line` | `before`, 2,500 `x`s + `·→·`, `after` | `before`, 2,500 `x`s, `after` | the whole line, far past any buffer, trimmed at its real end |
| `09_buffer_splits_trailing_blanks` | 995 `y`s + `·→·→·→·→·→`, `next` | 995 `y`s, `next` | the book's buffer (`MAXLINE` 1000) holds 999 characters, so it fills after the 4th blank or tab. The other 6 and the `'\n'` finish a line that has text, so the `'\n'` stays |
| `10_buffer_splits_inner_blanks` | 995 `z`s + `·→·→·→·→·→end` | the same line | the buffer fills inside the run again, but this time the line goes on: all 10 stay |

Each long line uses its own letter, so if the wrong line gets printed, the
diff shows which one.

## Changing these files

- The trailing blanks and tabs in the `.in` files are what the tests test.
  An editor that trims trailing whitespace on save (VS Code's
  `files.trimTrailingWhitespace`, or `trim_trailing_whitespace` in
  `.editorconfig`) would delete them, and the tests that use them would
  still pass, testing nothing. Create or change these files with `printf`,
  not an editor:

      printf 'tabs\t\t\nmixed \t \t\n' > 02_trailing_tabs.in

- Test 07 ends without a newline on purpose, in both the `.in` and the
  `.expected` file. The repo's `.editorconfig` sets
  `insert_final_newline = true`, so saving either file in VS Code adds one
  and breaks the test.
- Both files of test 06 are empty on purpose. Don't delete them: without the
  `.expected` file, `check.sh` fails the test with "no 06_empty_input.expected
  file".
- The long inputs were made like this:

      { printf '%995s' '' | tr ' ' y; printf ' \t \t \t \t \t\nnext\n'; } \
          > 09_buffer_splits_trailing_blanks.in

- Tests 09 and 10 are built around the book's `MAXLINE` of 1000. Their
  expected outputs don't depend on it, but they only catch the bug they were
  made for if the buffer fills inside the run of 10 blanks and tabs. With
  another `MAXLINE`, use `MAXLINE` − 5 letters instead of 995.
- The expected outputs come from the rules above. `sed` can apply the same
  rules, and it reproduces all ten byte for byte (GNU `sed` doesn't add a
  `'\n'` to a last line that lacks one):

      sed -E 's/[[:blank:]]+$//; /^$/d' NAME.in

- Only test 07 depends on never adding a `'\n'`. To end every line with one
  instead, change its expected output:

      printf 'hi\nend\n' > 07_no_final_newline.expected
