# Infinite Calc

A calculator evaluating expressions on integers of any size, written twice. It handles any number of operations (`+`, `-`, `*`, `/`, `%`, `^`), the usual priorities, parentheses and unary minus.

| Folder | Version | Stack |
| --- | --- | --- |
| [`cli/`](cli) | Command line | C, Makefile, Clang, Criterion, gcovr, clang-tidy |
| [`gui/`](gui) | Web page | TypeScript, React, Vite, Vitest, ESLint |

Both versions share the same use case and the same algorithms (numbers are decimal strings, no native big integers).

> [!WARNING]
> This code base is **not in a good state**. Your workflow is expected to catch it.

## CLI version (`cli/`)

Requirements: `clang`, `make`, `libcriterion-dev`, `gcovr`, `llvm` (for `llvm-cov`), `libclang-rt-dev`, `clang-tidy`.

| Command | Purpose |
| --- | --- |
| `make` | Build the `infinite_calc` executable |
| `make tests_run` | Build and run the unit tests |
| `make coverage` | Print the coverage report of the last `make tests_run` |
| `make lint` | Check the code quality with `clang-tidy` |
| `make clean` / `make fclean` / `make re` | Usual cleaning rules |

Usage:

```sh
./infinite_calc "(2 + 3) * 4 - 10 / 3"
./infinite_calc 123456789123456789 x 987654321987654321 + 1
```

The arguments are joined with spaces, so the expression can be quoted as a whole or not. Quote it when it contains `*` or parentheses, as the shell interprets them; `x` can be used instead of `*`.
`/` is the integer division, truncated toward zero, and `%` its remainder (same sign as the dividend). `^` is the power: it has the highest priority and is right associative (`2 ^ 3 ^ 2` is `2 ^ 9`, `-2 ^ 2` is `-4`); negative exponents are rejected.
The program exits with `84` on error (invalid expression, division by zero, negative exponent).

## GUI version (`gui/`)

Requirements: Node.js 24 (LTS).

| Command | Purpose |
| --- | --- |
| `npm ci` | Install the dependencies from `package-lock.json` |
| `npm run build` | Type-check and build the site into `dist/` |
| `npm test` | Run the unit tests |
| `npm run coverage` | Run the unit tests and print the coverage report |
| `npm run lint` | Check the code quality with ESLint |
| `npm run dev` | Start a local server to use the calculator |
