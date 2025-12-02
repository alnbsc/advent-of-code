/*
- a dial with only one arrow and arround it numbers 0 - 99 in order 
- clicks when turn the dial as it reaches a number
- input.txt contains sequence of rotations one per line
- L - rotate left (towards lower number), R - rotate right (towards highers numbers)
- distance value - how many clicks should rotate in that direction
- dial starts at 50
- actual password - number of time dial points at 0 in a whole sequence
== Part Two ==
- password method 0x434C49434B - count any click causes dail to point at zero during rotation
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int start = 0;
int end = 99;
int max = 100;
int current = 50;
int zero_counter = 0;

typedef struct DirectionDistance {
    char direction; // 'L' or 'R'
    int distance; // 1 - 99
} DirectionDistance;

/*
0 -> N
N -> 0
N -> 0 -> N
N -> 0 -> N -> 0 ...
*/

int to_left(int distance) {
    int hits = 0;
    if (distance > 0) {
        int first_t = current % max;
        if (first_t == 0) first_t = max;
        if (first_t <= distance) {
            hits = 1 + (distance - first_t) / max;
        }
    }
    zero_counter += hits;
    current = (current - (distance % max) + max) % max;
    return current;
}

int to_right(int distance) {
    int hits = 0;
    if (distance > 0) {
        int first_t = (max - current) % max;
        if (first_t == 0) first_t = max;
        if (first_t <= distance) {
            hits = 1 + (distance - first_t) / max;
        }
    }
    zero_counter += hits;
    current = (current + distance) % max;
    return current;
}


DirectionDistance parse_direction_and_distance_from_rotation(char rotation[]) {
    DirectionDistance result;
    result.direction = rotation[0];
    char string[10];
    strcpy(string, rotation + 1);
    result.distance = atoi(string);
    return result;
}

int main() {
    FILE *fileptr = fopen("input.txt", "r");
    if(fileptr == NULL) {
        printf("Error: Could not open input.txt\n");
        return 1;
    }
    
    char buffer[256];
    int count = 0;

    while(fgets(buffer, sizeof(buffer), fileptr) != NULL) {
        count++;
        DirectionDistance dd = parse_direction_and_distance_from_rotation(buffer);
        buffer[strcspn(buffer, "\n")] = '\0';
        printf("%d: %s \tDirection: %c, Distance: %d", count, buffer, dd.direction, dd.distance);
        int position;
        if(dd.direction == 'L') {
            position = to_left(dd.distance);
        } else if (dd.direction == 'R') {
            position = to_right(dd.distance);
        } else {
            printf("Invalid direction");
            return 1;
        }
        printf("\t Position: %d\n", position);
    }
    printf("Password: %d\n", zero_counter);
    fclose(fileptr);
    return 0;
}
