# Eight Queens Running Example

## Build

```bash
gcc eight_queens.c -o eight_queens
```

## Run

```bash
./eight_queens
```

The program uses global variables and backtracking. It prints every solution on screen and writes all results to `queens_result.txt`.

## Example Output

```text
Solution 1:
Q . . . . . . .
. . . . Q . . .
. . . . . . . Q
. . . . . Q . .
. . Q . . . . .
. . . . . . Q .
. Q . . . . . .
. . . Q . . . .

...
Total solutions: 92
```

## Acceptance Check

- Each row has exactly one queen.
- Each column has exactly one queen.
- No two queens share a diagonal.
- Total solution count should be `92`.
