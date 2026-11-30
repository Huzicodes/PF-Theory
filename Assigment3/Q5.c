/*
 * five-pointed star pattern program
 * side length parameter is n (odd number)
 * center is at the middle column
 * size is (3n - 2) rows by (4n - 3) columns
 */

#include <stdio.h>

int main()
{
    int n;
    int row;
    int column;
    int total_rows;
    int pattern_width;
    int middle_column;
    int left_position;
    int right_position;
    int inner_left;
    int inner_right;
    int offset;

    printf("Enter an odd number n: ");
    scanf("%d", &n);

    total_rows = 3 * n - 2;
    pattern_width = 4 * n - 3;
    middle_column = pattern_width / 2;
    left_position = middle_column;
    right_position = middle_column;

    for (row = 0; row < total_rows; row++)
    {
        inner_left = -1;
        inner_right = -1;

        if (row >= 2 * n - 1 && row < total_rows - 1)
        {
            offset = 1 + 2 * (row - (2 * n - 1));
            inner_left = middle_column - offset;
            inner_right = middle_column + offset;
        }

        if (row == n - 1)
        {
            // horizontal arms with n stars on each side
            for (column = 0; column < pattern_width; column++)
            {
                if (column < n || column >= pattern_width - n)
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
            for (column = 0; column < pattern_width; column++)
            {
                if (column == left_position || column == right_position || column == inner_left || column == inner_right)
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

        // update outer positions for next row
        if (row < n - 1)
        {
            left_position--;
            right_position++;
        }
        else if (row == n - 1)
        {
            left_position = 1;
            right_position = pattern_width - 2;
        }
        else if (row < 2 * n - 2)
        {
            left_position++;
            right_position--;
        }
        else
        {
            left_position--;
            right_position++;
        }
    }

    return 0;
}
