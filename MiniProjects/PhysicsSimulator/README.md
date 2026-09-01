# Physics simulator
#### Video Demo:  <(https://youtu.be/c6BLrZlgy14?si=HFlbhFbSDYj_GSjy)>
#### Description: Overview

This project is a command-line physics simulator written in C. Its main purpose is to solve and simulate projectile motion using a number of common kinematics variables. Instead of requiring the user to provide one fixed set of inputs, the program allows the user to choose which variables they already know and then attempts to calculate the remaining variables automatically. The program can work with initial velocity, launch angle, horizontal velocity (`Vx`), vertical velocity (`Vy`), flight time, maximum height, and horizontal range.

I designed this project to be more than a simple calculator. A traditional projectile-motion calculator might ask for initial velocity and angle and then immediately calculate the answer. My program instead behaves more like a small physics solver. The user can enter different combinations of values, and the program uses a collection of mathematical relationships to determine the missing information. Once enough valid information has been provided, the program checks whether the values are physically consistent and then simulates the motion of the projectile over time.

The simulator currently uses a gravitational acceleration of `9.8 m/s²` and the value of π stored as constants in the program. The calculations are based on basic projectile-motion equations and assume the simplified conditions represented by those equations.

## File Structure

The project currently consists of one C source file. The file contains the complete simulator, including the user interface, input validation, physics calculations, consistency checking, and projectile tracking.

The program begins by importing three standard libraries: `stdio.h`, `stdlib.h`, and `math.h`. `stdio.h` is used for terminal input and output, `stdlib.h` provides functions such as `exit()`, and `math.h` provides mathematical functions such as `sin()`, `cos()`, `sqrt()`, `atan()`, and `fabs()`.

The program also defines two constants:

```c
#define PI 3.141592653589793
#define G 9.8
```

These constants make the physics calculations easier to read and prevent the same values from being repeatedly written throughout the program.

## Data Structure

One of the main design choices I made was to store all of the projectile's variables inside a structure called `Kinematics`. The structure contains the initial velocity, launch angle, horizontal velocity, vertical velocity, flight time, maximum height, and horizontal range.

```c
typedef struct
{
    double velocity;
    double angle_deg;
    double vx;
    double vy;
    double time;
    double height;
    double range;
} Kinematics;
```

I chose to use a structure because all of these variables belong to the same physical problem. Instead of having many unrelated variables passed between different parts of the program, the structure allows the entire state of the simulation to be grouped into one object. This also makes the calculations easier to organize and gives the project a clearer overall design.

At the beginning of the program, the variables are initialized to `-1.0`. I use `-1.0` as an indicator that a value has not been provided or calculated yet. Since the program only accepts positive values for the physical inputs, `-1.0` can safely be used as a special "unknown" value.

## User Input and Menu System

The program uses a continuous menu inside a `while` loop. The user can choose which variable they want to enter:

1. Velocity
2. Angle
3. Vx
4. Vy
5. Time
6. Height
7. Range
8. DONE (Calculate)
9. Exit

The user can therefore enter variables in different orders rather than following one predetermined sequence. This was an intentional design decision because I wanted the program to feel more flexible than a normal calculator.

For example, a user could enter velocity and angle, or they could enter horizontal velocity and time, or another valid combination supported by the equations. The program keeps accepting input until the user selects the `DONE` option.

I also added input validation. The program uses `fgets()` to read input into a buffer and then uses `sscanf()` to convert the entered value. A value is accepted only if it can be successfully interpreted as a number and is greater than zero. If invalid input is entered, the program displays an error and asks for the value again. This prevents many common input mistakes from reaching the physics calculations.

The program also counts how many variables were entered. A minimum of two variables is required, while a maximum of three is allowed. This keeps the problem reasonably constrained and prevents the user from entering an unnecessary number of values.

## Automatic Solver

One of the most important features of the project is the automatic solver. Rather than creating a separate calculation system for every possible combination of input variables, I created a set of rules that the program repeatedly checks.

For example, if velocity and angle are available while `Vx` is unknown, the program calculates:

```c
double angle_rad = k.angle_deg * (PI / 180.0);
k.vx = k.velocity * cos(angle_rad);
```

Similarly, it can calculate `Vy` from the velocity and launch angle.

Other rules allow the program to calculate flight time from `Vy`, maximum height from `Vy`, range from `Vx` and time, `Vy` from time or height, `Vx` from range and time, velocity from `Vx` and `Vy`, and angle from `Vx` and `Vy`.

The solver repeats these rules while progress is being made. This means that a newly calculated value can immediately become useful for another calculation. For example, velocity and angle can produce `Vy`, and the newly calculated `Vy` can then be used to determine flight time and maximum height.

I chose this design because it avoids writing a large number of separate cases for every possible input combination. Instead, the program works as a small rule-based solver.

## Validation of Physical Consistency

After the solver finishes, the program checks whether enough variables have successfully been calculated. If an unsupported combination of inputs was supplied, the program reports an error instead of attempting to continue.

The program also performs a consistency check. It independently calculates the expected range and expected flight time and compares these values with the supplied or calculated values:

```c
double expected_range = k.vx * k.time;
double expected_time = (2.0 * k.vy) / G;
```

If the difference is larger than the tolerances used in the program, the simulator reports that the input values contradict each other and do not form a valid physical trajectory. This feature is important because simply calculating missing values is not enough if the original inputs disagree with one another.

## Trajectory Tracking

After the calculations are completed successfully, the simulator calls the `tracking()` function. This part of the program performs a step-by-step simulation of the projectile's movement.

The simulation begins at:

```c
current_x = 0.0;
current_y = 0.0;
current_time = 0.0;
```

and advances in increments of `0.1` seconds.

At every step, the program prints the current time, horizontal position, and vertical position. It then updates the position and decreases the vertical velocity according to gravitational acceleration.

The output therefore looks like a table containing values such as:

```text
Time    X       Y
------------------------
0.00    0.00    0.00
0.10    2.00    1.80
0.20    4.00    3.50
...
```

The simulation continues while the projectile's vertical position remains at or above zero. This provides a simple numerical representation of the projectile's trajectory rather than displaying only its final calculated values.

## Design Decisions and Goals

The main design decision behind this project was to prioritize flexibility. I wanted the user to be able to enter different known variables instead of being forced into one particular formula. This led to the rule-based solver design.

I also wanted the program to provide more than one final answer. The final output includes maximum height, flight time, and horizontal range, followed by a step-by-step tracking table. This makes the project both a calculator and a basic simulator.

Another important goal was to make the program resistant to invalid input. The menu, repeated input prompts, minimum and maximum input limits, and consistency checks were all included to make the program behave predictably when the user enters incorrect or contradictory information.

Overall, this project combines C programming fundamentals with mathematics and physics. It uses structures, loops, functions, arrays of characters for input buffering, conditional logic, file-level constants, mathematical library functions, and numerical simulation. Most importantly, it allowed me to build a program that takes a real-world physical problem, accepts user-defined information, calculates the missing values, checks the result, and then simulates the resulting motion.
