#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653589793
#define G 9.8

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

void tracking (double vx, double vy);

int main(void)
{
    Kinematics k;

    k.velocity = -1.0;
    k.angle_deg = -1.0;
    k.vx = -1.0;
    k.vy = -1.0;
    k.time = -1.0;
    k.height = -1.0;
    k.range = -1.0;

    int input_count = 0;
    int is_running = 1;
    char buffer[100];
    int selection;

    while(is_running == 1)
    {
        printf("What do you want to input?\n1. Velocity\n2. Angle\n3. Vx\n4. Vy\n5. Time\n6. Height\n7. Range\n8. DONE(Calculate)\n9. Exit\nSelection: ");

        if (fgets(buffer, sizeof(buffer), stdin) != NULL)
        {
            if (sscanf(buffer, "%d", &selection) == 1)
            {
                switch (selection)
                {
                    case 1:
                        printf("Initial velocity: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.velocity) == 1 && k.velocity > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nInitial velocity: ");
                                    }
                                }
                            }
                        break;
                    case 2:
                        printf("Launch angle: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.angle_deg) == 1 && k.angle_deg > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nLaunch angle: ");
                                    }
                                }
                            }
                        break;
                    case 3:
                        printf("Vx: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.vx) == 1 && k.vx > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nVx: ");
                                    }
                                }
                            }
                        break;
                    case 4:
                        printf("Vy: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.vy) == 1 && k.vy > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nVy: ");
                                    }
                                }
                            }
                        break;
                    case 5:
                        printf("Flight time: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.time) == 1 && k.time > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nFlight time: ");
                                    }
                                }
                            }
                        break;
                    case 6:
                        printf("Maximum height: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.height) == 1 && k.height > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nMaximum height: ");
                                    }
                                }
                            }
                        break;
                    case 7:
                        printf("Range: ");
                        while(1)
                            {
                                if (fgets(buffer, sizeof(buffer), stdin) != NULL)
                                {
                                    if (sscanf(buffer, "%lf", &k.range) == 1 && k.range > 0)
                                    {
                                        input_count++;
                                        break;
                                    }
                                    else
                                    {
                                        printf("Error: Please enter a positive number.\nRange: ");
                                    }
                                }
                            }
                        break;
                    case 8:
                        printf("Locking in variables...\n");
                        is_running = 0;
                        break;
                    case 9:
                        printf("Exiting program. Goodbye!\n");
                        exit(0);
                        break;
                    default:
                        printf("Error: Please pick a number from 1-9.\n");
                        break;
                }
            }
            else
            {
                printf("Error: Please enter a valid menu number (1-9).\n");
            }
        }
    }

    if (input_count < 2)
    {
        printf("\nError: Too few values! Please provide at least 2 variables.\n");
        return 1;
    }
    if (input_count > 3)
    {
        printf("\nError: Too many values! Please provide a maximum of 3 variables.\n");
        return 1;
    }

    int made_progress = 1;

    printf("\n--- Booting Solver Engine ---\n");

    while (made_progress == 1)
    {
        made_progress = 0;

        // RULE 1: If we have Velocity and Angle, but are missing Vx
        if (k.vx == -1.0 && k.velocity != -1.0 && k.angle_deg != -1.0)
        {
            double angle_rad = k.angle_deg * (PI / 180.0);
            k.vx = k.velocity * cos(angle_rad);
            made_progress = 1;
        }

        //RULE 2: If we have Velocity and Angle, but are missing Vy
        if (k.vy == -1.0 && k.velocity != -1.0 && k.angle_deg != -1.0)
        {
            double angle_rad = k.angle_deg * (PI / 180.0);
            k.vy = k.velocity * sin(angle_rad);
            made_progress = 1;
        }

        //RULE 3: If we have Vy, but are missing Time
        if (k.time == -1.0 && k.vy != -1.0)
        {
            k.time = (2.0 * k.vy) / G;
            made_progress = 1;
        }

        //RULE 4: If we have Vy, but are missing Height
        if (k.height == -1.0 && k.vx != -1.0 && k.vy != -1.0)
        {
            k.height = k.vy * k.vy / (2.0 * G);
            made_progress = 1;
        }

        //RULE 5: If we have Vx and Time, but are missing Range
        if (k.range == -1.0 && k.vx != -1.0 && k.time != -1.0)
        {
            k.range = k.vx * k.time;
            made_progress = 1;
        }

        //RULE 6: If we Time, but are missing Vy
        if (k.vy == -1.0 && k.time != -1.0)
        {
            k.vy = (k.time * G) / 2.0;
            made_progress = 1;
        }

        //RULE 7: If we have Height, but are missing Vy
        if (k.vy == -1.0 && k.height != -1.0)
        {
            k.vy = sqrt(k.height * 2.0 * G);
            made_progress = 1;
        }

        //RULE 8: If we have Range and Time, but are missing Vx
        if (k.vx == -1.0 && k.range != -1.0 && k.time != -1.0)
        {
            k.vx = k.range / k.time;
            made_progress = 1;
        }

        //RULE 9: If we have Vx and Vy, but are missing Velocity
        if (k.velocity == -1.0 && k.vx != -1.0 && k.vy != -1.0)
        {
            k.velocity = sqrt(k.vx * k.vx + k.vy * k.vy);
            made_progress = 1;
        }

        //RULE 10: If we have Vx and Vy, but are missing Angle
        if (k.angle_deg == -1.0 && k.vx != -1.0 && k.vy != -1.0)
        {
            k.angle_deg = atan(k.vy / k.vx) * (180.0 / PI);
            made_progress = 1;
        }
    }

    if (k.time == -1.0 || k.height == -1.0 || k.range == -1.0 || k.vx == -1.0 || k.vy == -1.0)
    {
        printf("\nError: Insufficient or unsupported combination of inputs! Please provide a valid set of variables.\n");
        return 1;
    }

    double expected_range = k.vx * k.time;
    double expected_time = (2.0 * k.vy) / G;

    if (fabs(k.range - expected_range) > 1.0 || fabs(k.time - expected_time) > 0.5)
    {
        printf("\nError: The input values contradict each other and do not form a valid physical trajectory!\n");
        return 1;
    }

    printf("Maximum height: %.2f m\n", k.height);
    printf("Flight time: %.2f s\n", k.time);
    printf("Range: %.2f m\n", k.range);

    tracking(k.vx, k.vy);

    return 0;
}

void tracking(double vx, double vy)
{
    printf("\nTime\tX\tY\n");
    printf("------------------------\n");

    double current_x = 0.0;
    double current_y = 0.0;
    double current_time = 0.0;
    double dt = 0.1;

    while (current_y >= 0.0)
    {
        printf("%.2f\t%.2f\t%.2f\n", current_time, current_x, current_y);

        current_time += dt;

        current_x = current_x + vx * dt;
        current_y = current_y + vy * dt;
        vy = vy - G * dt;
    }
}
