//Q1
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

struct Dot {
    int type;
    float x;
    float y;
};

struct Line {
    int type;
    float x1, y1;
    float x2, y2;
};

struct Triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

struct Square {
    int type;
    float x, y, side;
};

struct Rectangle {
    int type;
    float x, y, width, height;
};

float calculateProperty(void *shapePtr, int propertyType);

int main() {
    int Type, propertytype;
    printf("\n0. Dot");
    printf("\n1. Line");
    printf("\n2. Triangle");
    printf("\n3. Square");
    printf("\n4. Rectangle");
    printf("\nEnter shape type: ");
    scanf("%d", &Type);

    printf("\n1. Area");
    printf("\n2. Perimeter");
    printf("\n3. Length");
    printf("\n4. Distance from origin");
    printf("\nEnter property type: ");
    scanf("%d", &propertytype);

    // Dynamic memory allocation
    struct Dot *d = (struct Dot*)malloc(sizeof(struct Dot));
    struct Line *l = (struct Line*)malloc(sizeof(struct Line));
    struct Triangle *t = (struct Triangle*)malloc(sizeof(struct Triangle));
    struct Square *s = (struct Square*)malloc(sizeof(struct Square));
    struct Rectangle *r = (struct Rectangle*)malloc(sizeof(struct Rectangle));

    if (d == NULL || l == NULL || t == NULL ||
        s == NULL || r == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    d->type = 0;
    l->type = 1;
    t->type = 2;
    s->type = 3;
    r->type = 4;

    d->x = 0.0;
    d->y = 2.0;

    l->x1 = 2.0;
    l->y1 = 3.0;
    l->x2 = 4.0;
    l->y2 = 5.0;

    t->x1 = 1.0;
    t->y1 = 2.0;
    t->x2 = 6.0;
    t->y2 = 5.0;
    t->x3 = 2.0;
    t->y3 = 1.0;

    s->x = 1.0;
    s->y = 2.0;
    s->side = 4.0;

    r->x = 1.0;
    r->y = 4.0;
    r->width = 5.0;
    r->height = 2.0;

    void *shapes[5] = {d, l, t, s, r};

    if (Type >= 0 && Type <= 4) {

        float result = calculateProperty(shapes[Type], propertytype);

        if (propertytype >= 1 && propertytype <= 4) {
            printf("\nCalculated result: %.2f\n", result);
        }

    }
    else {
        printf("\nInvalid shape type!\n");
    }

    free(d);
    free(l);
    free(t);
    free(s);
    free(r);

    return 0;
}

float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int*)shapePtr;

    switch(type) {
        case 0: {
            struct Dot *d = (struct Dot*)shapePtr;

            if (propertyType == 1 || propertyType == 2 ||
                propertyType == 3) {
                return 0.0;
            }
            else if (propertyType == 4) {
                return sqrt(pow(d->x, 2) + pow(d->y, 2));
            }
            else {
                printf("Invalid property type!\n");
                return 0.0;
            }
        }

        case 1: {  // Line

            struct Line *l = (struct Line*)shapePtr;

            if (propertyType == 1 || propertyType == 2) {
                return 0.0;
            }
            else if (propertyType == 3) {
                return sqrt(pow(l->x2 - l->x1, 2) +
                            pow(l->y2 - l->y1, 2));
            }
            else if (propertyType == 4) {
                return sqrt(pow(l->x1, 2) + pow(l->y1, 2));
            }
            else {
                printf("Invalid property type!\n");
                return 0.0;
            }
        }

        case 2: {
            struct Triangle *t = (struct Triangle*)shapePtr;

            if (propertyType == 1) {

                return 0.5 * fabs(
                    t->x1 * (t->y2 - t->y3) +
                    t->x2 * (t->y3 - t->y1) +
                    t->x3 * (t->y1 - t->y2)
                );

            }
            else if (propertyType == 2) {

                float side1 = sqrt(pow(t->x2 - t->x1, 2) +
                                   pow(t->y2 - t->y1, 2));

                float side2 = sqrt(pow(t->x3 - t->x2, 2) +
                                   pow(t->y3 - t->y2, 2));

                float side3 = sqrt(pow(t->x1 - t->x3, 2) +
                                   pow(t->y1 - t->y3, 2));

                return side1 + side2 + side3;

            }
            else if (propertyType == 3) {
                return 0.0;
            }
            else if (propertyType == 4) {
                return sqrt(pow(t->x1, 2) + pow(t->y1, 2));
            }
            else {
                printf("Invalid property type!\n");
                return 0.0;
            }
        }

        case 3: {
            struct Square *s = (struct Square*)shapePtr;

            if (propertyType == 1) {
                return s->side * s->side;
            }
            else if (propertyType == 2) {
                return 4 * s->side;
            }
            else if (propertyType == 3) {
                return s->side * sqrt(2);
            }
            else if (propertyType == 4) {
                return sqrt(pow(s->x, 2) + pow(s->y, 2));
            }
            else {
                printf("Invalid property type!\n");
                return 0.0;
            }
        }

        case 4: {
            struct Rectangle *r = (struct Rectangle*)shapePtr;

            if (propertyType == 1) {
                return r->width * r->height;
            }
            else if (propertyType == 2) {
                return 2 * (r->width + r->height);
            }
            else if (propertyType == 3) {
                return sqrt(pow(r->width, 2) +
                            pow(r->height, 2));
            }
            else if (propertyType == 4) {
                return sqrt(pow(r->x, 2) + pow(r->y, 2));
            }
            else {
                printf("Invalid property type!\n");
                return 0.0;
            }
        }

        default:
            printf("Invalid shape type!\n");
            return 0.0;
    }
}
