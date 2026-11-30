/*
 * pentagon pattern program
 * side length is n (odd number)
 * center is at the middle column of a (2n - 1) by (2n - 1) grid
 */

#include <stdio.h>

int main()
{
    int n;
    int row;
    int column;
    int pattern_width;
    int middle_column;
    int left_position;
    int right_position;
    int base_half;

    printf("Enter an odd number n: ");
    scanf("%d", &n);

    pattern_width = 2 * n - 1;
    middle_column = pattern_width / 2;
    left_position = middle_column;
    right_position = middle_column;
    base_half = n / 2;

    for (row = 0; row < pattern_width; row++)
    {
        if (row == pattern_width - 1)
        {
            // print the bottom side with n stars in the middle
            for (column = 0; column < pattern_width; column++)
            {
                if (column >= middle_column - base_half && column <= middle_column + base_half)
                {
                    printf("*");
                }
                else
                {
                    printf(" ");
                }
            }
        }
        else
        {
            // print left and right sides of the pentagon
            for (column = 0; column <= right_position; column++)
            {
                if (column == left_position || column == right_position)
                {
                    printf("*");
                }
                else
                {
                    printf(" ");
                }
            }
        }

        printf("\n");

        // move sides outward until middle row, then inward
        if (row < middle_column)
        {
            left_position--;
            right_position++;
        }
        else
        {
            left_position++;
            right_position--;
        }
    }

    return 0;
}
