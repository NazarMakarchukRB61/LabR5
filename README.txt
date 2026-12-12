LABORATORY WORK 5 - FILE OPERATIONS
Variant: 9

Project files:
- LR5_project.cbp Code::Blocks project file (open this file to build and run).
- main.c      Main program.
- funcs.c     Mathematical function and file operations.
- funcs.h     Function prototypes and Doxygen comments.
- input.txt   Input data file.

Files created after running the program:
- results.txt Text table with student and group information.
- table.bin  Binary file: number of rows followed by pairs x and f(x).

IMPORTANT:
Before running the program, edit input.txt:
1. X1 - initial argument value.
2. X2 - final argument value.
3. N - number of points.
4. delta - argument step.
5. Group code.
6. Student surname and name.

The input values must satisfy:
X2 = X1 + (N - 1) * delta.

The example values in input.txt are demonstration values. Replace the group
code, student name, and interval with your own data from Laboratory Work 1.

The mathematical function for variant 9:
f(x) = 4 * (x / 10 - 2)^3 - 15*x + 12.

How to open in Code::Blocks:
1. Open LR5_project.cbp.
2. Select the Debug target.
3. Choose Build and Run (F9).
4. Keep input.txt in the project folder; the project working directory is set to this folder.

Build manually with GCC:
gcc -std=c99 -Wall -Wextra -pedantic main.c funcs.c -lm -o LR5

Run the program from the project directory so that input.txt can be found.
