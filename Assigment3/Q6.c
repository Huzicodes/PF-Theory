#include <stdio.h>
#include <stdlib.h>

// this stores one pair of numbers and their cube sum.
typedef struct
{
    unsigned long long sum;

    unsigned long long first_number;
    unsigned long long second_number;

} node;


// swap two nodes.
void swap_nodes(
    node *first_node,
    node *second_node
)
{
    node temporary_node;

    temporary_node = *first_node;

    *first_node = *second_node;

    *second_node = temporary_node;
}


// add a new node to the min heap.
void add_to_heap(
    node **heap,
    int *heap_size,
    int *heap_capacity,
    node new_node
)
{
    // make the heap bigger when it is full.
    if (*heap_size == *heap_capacity)
    {
        *heap_capacity = *heap_capacity * 2;

        *heap =
            realloc(
                *heap,
                *heap_capacity * sizeof(node)
            );
    }


    // put the new node at the end.
    int current_position;

    current_position = *heap_size;

    (*heap)[current_position] = new_node;

    *heap_size = *heap_size + 1;


    // move it up until the heap is correct.
    while (current_position > 0)
    {
        int parent_position;

        parent_position = (current_position - 1) / 2;

        // stop when the parent is already smaller.
        if (
            (*heap)[parent_position].sum <=
            (*heap)[current_position].sum
        )
        {
            break;
        }

        swap_nodes(
            &(*heap)[parent_position],
            &(*heap)[current_position]
        );

        current_position = parent_position;
    }
}


// remove and return the smallest node.
node remove_smallest(
    node *heap,
    int *heap_size
)
{
    node smallest_node;

    smallest_node = heap[0];

    *heap_size = *heap_size - 1;

    // move the last node to the first position.
    if (*heap_size > 0)
    {
        heap[0] = heap[*heap_size];
    }


    int current_position;

    current_position = 0;


    // move the first node down until the heap is correct.
    while (1)
    {
        int left_position;
        int right_position;
        int smallest_position;

        left_position =
            2 * current_position + 1;

        right_position =
            2 * current_position + 2;

        smallest_position =
            current_position;


        // check the left child.
        if (left_position < *heap_size)
        {
            if (
                heap[left_position].sum <
                heap[smallest_position].sum
            )
            {
                smallest_position = left_position;
            }
        }


        // check the right child.
        if (right_position < *heap_size)
        {
            if (
                heap[right_position].sum <
                heap[smallest_position].sum
            )
            {
                smallest_position = right_position;
            }
        }


        // stop when the current node is already the smallest.
        if (smallest_position == current_position)
        {
            break;
        }


        swap_nodes(
            &heap[current_position],
            &heap[smallest_position]
        );

        current_position = smallest_position;
    }


    return smallest_node;
}


int main(
    int argument_count,
    char *argument_values[]
)
{
    // check that n was given from the command line.
    if (argument_count != 2)
    {
        printf(
            "usage: %s <n>\n",
            argument_values[0]
        );

        return 1;
    }


    int required_number;

    required_number =
        atoi(argument_values[1]);


    // n must be at least 1.
    if (required_number < 1)
    {
        printf("n must be at least 1\n");

        return 1;
    }


    // start with a small heap.
    int heap_capacity;
    int heap_size;

    heap_capacity = 16;
    heap_size = 0;


    node *heap;

    heap =
        malloc(
            heap_capacity * sizeof(node)
        );


    // start with 1^3 + 1^3.
    add_to_heap(
        &heap,
        &heap_size,
        &heap_capacity,
        (node)
        {
            2,
            1,
            1
        }
    );


    // keep track of the biggest first number added.
    unsigned long long biggest_first_number;

    biggest_first_number = 1;


    // count how many taxicab numbers were found.
    int found_numbers;

    found_numbers = 0;


    // keep the previous node for checking equal sums.
    node previous_node =
    {
        0,
        0,
        0
    };


    // stop printing the same result twice.
    int already_printed;

    already_printed = 0;


    // keep searching until we find n numbers.
    while (found_numbers < required_number)
    {
        // add another row when its first cube is not too large.
        while (heap_size > 0)
        {
            unsigned long long next_first_number;
            unsigned long long next_first_cube;

            next_first_number =
                biggest_first_number + 1;

            next_first_cube =
                next_first_number *
                next_first_number *
                next_first_number;

            if (heap[0].sum < next_first_cube)
            {
                break;
            }


            biggest_first_number =
                next_first_number;


            add_to_heap(
                &heap,
                &heap_size,
                &heap_capacity,
                (node)
                {
                    2 * next_first_cube,
                    biggest_first_number,
                    biggest_first_number
                }
            );
        }


        // remove the smallest sum.
        node current_node;

        current_node =
            remove_smallest(
                heap,
                &heap_size
            );


        // make the second number one bigger.
        unsigned long long next_second_number;

        next_second_number =
            current_node.second_number + 1;


        // find the new cube sum.
        unsigned long long next_second_cube;
        unsigned long long new_sum;

        next_second_cube =
            next_second_number *
            next_second_number *
            next_second_number;

        new_sum =
            current_node.first_number *
            current_node.first_number *
            current_node.first_number
            +
            next_second_cube;


        // put the next pair back into the heap.
        add_to_heap(
            &heap,
            &heap_size,
            &heap_capacity,
            (node)
            {
                new_sum,
                current_node.first_number,
                next_second_number
            }
        );


        // check if two different pairs have the same sum.
        if (current_node.sum == previous_node.sum)
        {
            if (already_printed == 0)
            {
                found_numbers = found_numbers + 1;

                printf(
                    "%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                    found_numbers,
                    current_node.sum,
                    previous_node.first_number,
                    previous_node.second_number,
                    current_node.first_number,
                    current_node.second_number
                );

                already_printed = 1;
            }
        }
        else
        {
            previous_node = current_node;

            already_printed = 0;
        }
    }


    // free the heap memory.
    free(heap);

    return 0;
}
