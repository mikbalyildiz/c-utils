# Contributing

**English** | [Türkçe](../tr/KATKI.md)

Thanks for taking the time to improve c-utils. Bug reports, fixes and new
helpers are all welcome.

## Before you open a pull request

1. Open an issue first for anything larger than a small fix, so we can
   agree on the API.
2. Build and run the tests:

   ```sh
   make test        # every module, with -Werror and sanitizers
   make example     # build and run the examples
   ```

3. Every change goes into both trees: `en/code` (English comments) and
   `tr/kodlar` (the same code with Turkish comments). Update the module's
   README in both when you add or change a public function.

## Code style

- C99 only, no compiler extensions; the build uses `-Wall -Wextra -Wpedantic -Werror`.
- Document every public function in its header: what it returns and who frees the memory.
- Prefix functions with the module name (`str_`, `vec_`, `log_`).
- Add tests for new code in the module's `tests/` folder.
- Formatting follows `.editorconfig`.

## Commit messages

[Conventional Commits](https://www.conventionalcommits.org/) with the
module as scope, for example `feat(strutil): add str_title_case` or
`fix(log): flush the file on shutdown`.
