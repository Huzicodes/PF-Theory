#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// structs for a dot (x,y) and a line(starting coordinates , terminating coordinates)

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1, y1;
    double x2, y2;
} Line;

// for finding length of line:
double calculate_property(void *shape, int property_type) {
    Line *line = (Line *)shape;
    double x_diff = line->x2 - line->x1;
    double y_diff = line->y2 - line->y1;
    
    if (property_type == 0) { // 0: length
        return sqrt(x_diff * x_diff + y_diff * y_diff); // distance formula
    }
    return 0; // if execution flow reaches here, it means shape is dot which has length 0
}

Line* compute_convex_hull(const Dot* points, int n, int* hull_edge_count) {
    Line *hull_lines = malloc(n * sizeof(Line));
    int left_point = 0; // the first point of the convex hull

    for (int i = 1; i < n; i++) {
        if (points[i].x < points[left_point].x) {
            // the lesser the 'x', the farther we are to the left (for the left-most point)
            left_point = i;
        }
    }

    int current_point = left_point; // the start
    *hull_edge_count = 0;

    // for making convex hull :
    do {
        int next_point = (current_point + 1) % n;
        // initial / temporary guess is the next point (+1 to the current point). MODn avoids out-of-bounds error

        for (int i = 0; i < n; i++) {
            if (i == current_point) continue; // to avoid comparison to itself

            /*
            * Here, we use geometry:
            * If the cross product of a vector1 (from currentpoint/leftmostpoint to nextpoint) and a vector2(from currentpoint/leftmostpoint to ith point) is +ve:
            * It means the ith point is the farther to left of nextpoint; thereby, becoming the new nextpoint
            */

            double cross = (points[next_point].x - points[current_point].x) * (points[i].y - points[current_point].y) - 
                           (points[next_point].y - points[current_point].y) * (points[i].x - points[current_point].x);

            if (cross > 0) {
                next_point = i;
            }
        }

        hull_lines[*hull_edge_count].type = 1; // 1: line
        // populating starting and terminating points of the line-segment
        hull_lines[*hull_edge_count].x1 = points[current_point].x;
        hull_lines[*hull_edge_count].y1 = points[current_point].y;
        hull_lines[*hull_edge_count].x2 = points[next_point].x;
        hull_lines[*hull_edge_count].y2 = points[next_point].y;

        *hull_edge_count = *hull_edge_count + 1; // a line-segment added
        current_point = next_point; // moving to the next line segment; the terminating point of the last line segment is the starting point of the next line segment

    } while (current_point != left_point); // until we reach back to the dot where we started

    return hull_lines;
}

int main() {
    FILE *file = fopen("points.txt", "r"); // opening csv in READ mode
    int number_of_points;
    
    fscanf(file, "%d", &number_of_points); // first data in csv is always an int

    Dot *points = malloc(number_of_points * sizeof(Dot)); // 1D array of dots

    // for reading points :
    for (int i = 0; i < number_of_points; i++) {
        fscanf(file, "%lf,%lf", &points[i].x, &points[i].y); // reading in csv format: x,y
        points[i].type = 0; // 0: dot 1: line
    }
    fclose(file);

    int hull_edge_count;
    Line *hull_lines = compute_convex_hull(points, number_of_points, &hull_edge_count);

    double total_perimeter = 0;

    for (int i = 0; i < hull_edge_count; i++) {
        double line_length = calculate_property(&hull_lines[i], 0); // 0: length

        // edge # : (x1,y1) to (x2,y2) length = ___
        printf("edge %d: (%.4lf, %.4lf) to (%.4lf, %.4lf) length = %.4lf\n", 
               i + 1, hull_lines[i].x1, hull_lines[i].y1, 
               hull_lines[i].x2, hull_lines[i].y2, line_length);

        total_perimeter += line_length; // perimeter is sum_of_lengths_of_all_edges
    }

    printf("total perimeter = %.4lf\n", total_perimeter);

    free(points);
    free(hull_lines);

    return 0;
}