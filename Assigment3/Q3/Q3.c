#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// these ints are used as IDs that go with each shape to identify which shape it is
#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4

// These labels determine the geometric property of shape
#define AREA 65
#define PERIMETER 80
#define LENGTH 76
#define DISTANCE_FROM_ORIGIN 68

// These are the structs for each shape

typedef struct
{
    int type;
    int x, y;
} dot;

typedef struct
{
    int type;
    int x1, y1, x2, y2;
} line;

typedef struct
{
    int type;
    int x1, y1, x2, y2, x3, y3;
} triangle;

typedef struct
{
    int type;
    int x1, y1, x2, y2, x3, y3, x4, y4;
} square;

typedef struct
{
    int type;
    int x1, y1, x2, y2, x3, y3, x4, y4;
} rectangle;

float calculateProperty(void *shape, int property)
{
    int tag = *(int *)shape; // accessing the first element of struct

    switch (tag)
    {
    case DOT:
    {
        dot *myDot = (dot *)shape;
        return sqrtf(pow(myDot->x, 2) + pow(myDot->y, 2)); // using distance formula from origin
    }
    break;
    case LINE:
    {
        line *myLine = (line *)shape;
        switch (property)
        {
        case LENGTH:
        {
            return sqrtf(pow(myLine->x2 - myLine->x1, 2) + pow(myLine->y2 - myLine->y1, 2));
            break;
            // using distance formula between the two points
        }
        case DISTANCE_FROM_ORIGIN:
            return sqrtf(pow(myLine->x1, 2) + pow(myLine->y1, 2));
            break; // using distance formula from origin
        }
    }
    break;
    case TRIANGLE:
    {
        triangle *myTriangle = (triangle *)shape;
        switch (property)
        {
        case AREA:
        {
            return (float)(0.5 * ((myTriangle->x1 * (myTriangle->y2 - myTriangle->y3)) + (myTriangle->x2 * (myTriangle->y3 - myTriangle->y1)) + (myTriangle->x3 * (myTriangle->y1 - myTriangle->y2))));
            break;
            // area of triangle = 0.5 x ((x1x(y2-y3)) + (x2x(y3-y1)) + (x3x(y1-y2)))
        }
        case PERIMETER:
        {
            return sqrtf(pow(myTriangle->x2 - myTriangle->x1, 2) + pow(myTriangle->y2 - myTriangle->y1, 2)) + sqrtf(pow(myTriangle->x3 - myTriangle->x2, 2) + pow(myTriangle->y3 - myTriangle->y2, 2)) + sqrtf(pow(myTriangle->x1 - myTriangle->x3, 2) + pow(myTriangle->y1 - myTriangle->y3, 2));
            break;
            // perimeter of triangle = sum of lengths of all sides
        }
        case DISTANCE_FROM_ORIGIN:
            return sqrtf(pow(myTriangle->x1, 2) + pow(myTriangle->y1, 2));
            break; // using distance formula from origin
        }
    }
    break;
    case SQUARE:
    {
        square *mySquare = (square *)shape;
        switch (property)
        {
        case AREA:
        {
            return (float)(pow(mySquare->x2 - mySquare->x1, 2) + pow(mySquare->y2 - mySquare->y1, 2));
            break;
            // area of square = (length of side)^2
        }
        case PERIMETER:
        {
            return 4.0 * (sqrtf(pow(mySquare->x2 - mySquare->x1, 2) + pow(mySquare->y2 - mySquare->y1, 2)));
            break;
            // perimeter of square = 4 x length of side
        }
        case DISTANCE_FROM_ORIGIN:
            return sqrtf(pow(mySquare->x1, 2) + pow(mySquare->y1, 2));
            break; // using distance formula from origin
        }
    }
    break;
    case RECTANGLE:
    {
        rectangle *myRectangle = (rectangle *)shape;
        switch (property)
        {
        case AREA:
        {
            return sqrtf(pow(myRectangle->x2 - myRectangle->x1, 2) + pow(myRectangle->y2 - myRectangle->y1, 2)) * sqrtf(pow(myRectangle->x3 - myRectangle->x2, 2) + pow(myRectangle->y3 - myRectangle->y2, 2));
            break;
            // area of rectangle = length x breadth
        }
        case PERIMETER:
        {
            return 2.0 * (sqrtf(pow(myRectangle->x2 - myRectangle->x1, 2) + pow(myRectangle->y2 - myRectangle->y1, 2)) + sqrtf(pow(myRectangle->x3 - myRectangle->x2, 2) + pow(myRectangle->y3 - myRectangle->y2, 2)));
            break;
            // perimeter of rectangle = 2 x (length + breadth)
        }
        case DISTANCE_FROM_ORIGIN:
            return sqrtf(pow(myRectangle->x1, 2) + pow(myRectangle->y1, 2));
            break; // using distance formula from origin
        }
    }
    break;
    }
}

int main(void)
{
    printf("\t\t\t\tCREATE AND INVESTIGATE SHAPES\n");

    int choice;
    int n = 0;         // number of shapes created
    void *shapes[100]; // I hope the user doesn't create more than 100 shapes
    int proceed = 1;

    do
    {
        printf("\nWhich shape do you want to create?\n\t0: Dot\n\t1: Line\n\t2: Triangle\n\t3: Square\n\t4: Rectangle\n\t5: Exit\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 5)
        {
            proceed = 0;
            break; // assuming user immediately exits without creating any shape
        }

        n++;
        switch (choice)
        {
        case DOT:
        {
            dot *Dot = malloc(sizeof(dot));
            Dot->type = DOT;
            printf("\nEnter the coordinates of the dot (x y): ");
            scanf("%d %d", &(Dot->x), &(Dot->y)); // accessing the address of the struct's element
            shapes[n - 1] = (void *)Dot;
            printf("\nWhat do you want to find out about your dot?\n1. Area and Length\n2. Distance from origin\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                printf("\nThe area of the dot is 0\nThe length of the dot is 0");
            }
            else if (choice == 2)
            {
                printf("\nThe Distance of dot from origin is %.2f\n", calculateProperty(shapes[n - 1], DISTANCE_FROM_ORIGIN));
            }
            else
                printf("\nInvalid choice");
        }
        break;
        case LINE:
        {
            line *Line = malloc(sizeof(line));
            Line->type = LINE;
            printf("\nEnter the starting coordinates of the Line (x1 y1): ");
            scanf("%d %d", &(Line->x1), &(Line->y1)); // accessing the address of the struct's element
            printf("\nEnter the terminating coordinates of the Line (x2 y2): ");
            scanf("%d %d", &(Line->x2), &(Line->y2)); // accessing the address of the struct's element
            shapes[n - 1] = (void *)Line;
            printf("\nWhat do you want to find out about your line?\n1. Area and Length\n2. Distance from origin\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                printf("\nThe area of the line is 0\nThe Length of line is %.2f\n", calculateProperty(shapes[n - 1], LENGTH));
            }
            else if (choice == 2)
            {
                printf("\nThe Distance of line from origin is %.2f\n", calculateProperty(shapes[n - 1], DISTANCE_FROM_ORIGIN));
            }
            else
                printf("\nInvalid choice");
        }
        break;
        case TRIANGLE:
        {
            triangle *Triangle = malloc(sizeof(triangle));
            Triangle->type = TRIANGLE;
            printf("\nEnter the first vertex of the triangle (x1 y1): ");
            scanf("%d %d", &(Triangle->x1), &(Triangle->y1)); // accessing the address of the struct's element
            printf("\nEnter the second vertex of the triangle (x2 y2): ");
            scanf("%d %d", &(Triangle->x2), &(Triangle->y2)); // accessing the address of the struct's element
            printf("\nEnter the third vertex of the triangle (x3 y3): ");
            scanf("%d %d", &(Triangle->x3), &(Triangle->y3)); // accessing the address of the struct's element
            shapes[n - 1] = (void *)Triangle;
            printf("\nWhat do you want to find out about your triangle?\n1. Area and Perimeter\n2. Distance from origin\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                printf("\nThe Area of triangle is %.2f\n", calculateProperty(shapes[n - 1], AREA));
                printf("\nThe Perimeter of triangle is %.2f\n", calculateProperty(shapes[n - 1], PERIMETER));
            }
            else if (choice == 2)
            {
                printf("\nThe Distance of triangle from origin is %.2f\n", calculateProperty(shapes[n - 1], DISTANCE_FROM_ORIGIN));
            }
            else
                printf("\nInvalid choice");
        }
        break;
        case SQUARE:
        {
            square *Square = malloc(sizeof(square));
            Square->type = SQUARE;
            printf("\nEnter the first vertex of the square (x1 y1): ");
            scanf("%d %d", &(Square->x1), &(Square->y1)); // accessing the address of the struct's element
            printf("\nEnter the second vertex of the square (x2 y2): ");
            scanf("%d %d", &(Square->x2), &(Square->y2)); // accessing the address of the struct's element
            printf("\nEnter the third vertex of the square (x3 y3): ");
            scanf("%d %d", &(Square->x3), &(Square->y3)); // accessing the address of the struct's element
            printf("\nEnter the fourth vertex of the square (x4 y4): ");
            scanf("%d %d", &(Square->x4), &(Square->y4)); // accessing the address of the struct's element
            shapes[n - 1] = (void *)Square;
            printf("\nWhat do you want to find out about your square?\n1. Area and Perimeter\n2. Distance from origin\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                printf("\nThe Area of square is %.2f\n", calculateProperty(shapes[n - 1], AREA));
                printf("\nThe Perimeter of square is %.2f\n", calculateProperty(shapes[n - 1], PERIMETER));
            }
            else if (choice == 2)
            {
                printf("\nThe Distance of square from origin is %.2f\n", calculateProperty(shapes[n - 1], DISTANCE_FROM_ORIGIN));
            }
            else
                printf("\nInvalid choice");
        }
        break;
        case RECTANGLE:
        {
            rectangle *Rectangle = malloc(sizeof(rectangle));
            Rectangle->type = RECTANGLE;
            printf("\nEnter the first vertex of the rectangle (x1 y1): ");
            scanf("%d %d", &(Rectangle->x1), &(Rectangle->y1)); // accessing the address of the struct's element
            printf("\nEnter the second vertex of the rectangle (x2 y2): ");
            scanf("%d %d", &(Rectangle->x2), &(Rectangle->y2)); // accessing the address of the struct's element
            printf("\nEnter the third vertex of the rectangle (x3 y3): ");
            scanf("%d %d", &(Rectangle->x3), &(Rectangle->y3)); // accessing the address of the struct's element
            printf("\nEnter the fourth vertex of the rectangle (x4 y4): ");
            scanf("%d %d", &(Rectangle->x4), &(Rectangle->y4)); // accessing the address of the struct's element
            shapes[n - 1] = (void *)Rectangle;
            printf("\nWhat do you want to find out about your rectangle?\n1. Area and Perimeter\n2. Distance from origin\nEnter your choice: ");
            scanf("%d", &choice);
            if (choice == 1)
            {
                printf("\nThe Area of rectangle is %.2f\n", calculateProperty(shapes[n - 1], AREA));
                printf("\nThe Perimeter of rectangle is %.2f\n", calculateProperty(shapes[n - 1], PERIMETER));
            }
            else if (choice == 2)
            {
                printf("\nThe Distance of rectangle from origin is %.2f\n", calculateProperty(shapes[n - 1], DISTANCE_FROM_ORIGIN));
            }
            else
                printf("\nInvalid choice");
        }
        break;
        }
    } while (proceed == 1);

    for (int i = 0; i < n; i++)
    {
        free(shapes[i]);
    }

    return 0;
}