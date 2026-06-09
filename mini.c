
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define ROWS 25
#define COLS 80
#define MAX_OBJECTS 100

typedef enum {
    OBJ_NONE,
    OBJ_CIRCLE,
    OBJ_RECTANGLE,
    OBJ_LINE,
    OBJ_TRIANGLE
} ObjectType;

typedef struct {
    int id;
    ObjectType type;
    int x1, y1;
    int x2, y2;
    int x3, y3;
    int radius;
} GraphicObject;

static GraphicObject objects[MAX_OBJECTS];
static int objectCount = 0;
static int nextId = 1;
static char canvas[ROWS][COLS];

void clear_canvas(void) {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            canvas[r][c] = '_';
        }
    }
}

void display_canvas(void) {
    clear_canvas();

    for (int i = 0; i < objectCount; ++i) {
        GraphicObject *obj = &objects[i];
        switch (obj->type) {
            case OBJ_CIRCLE: {
                int cx = obj->x1;
                int cy = obj->y1;
                int r = obj->radius;
                for (int y = cy - r; y <= cy + r; ++y) {
                    for (int x = cx - r; x <= cx + r; ++x) {
                        if (x >= 0 && x < COLS && y >= 0 && y < ROWS) {
                            double d = sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy));
                            if (d <= r + 0.4 && d >= r - 0.6) {
                                canvas[y][x] = '*';
                            }
                        }
                    }
                }
                break;
            }
            case OBJ_RECTANGLE: {
                int left = obj->x1;
                int top = obj->y1;
                int right = obj->x2;
                int bottom = obj->y2;
                if (left > right) { int tmp = left; left = right; right = tmp; }
                if (top > bottom) { int tmp = top; top = bottom; bottom = tmp; }
                for (int x = left; x <= right; ++x) {
                    if (top >= 0 && top < ROWS && x >= 0 && x < COLS) canvas[top][x] = '*';
                    if (bottom >= 0 && bottom < ROWS && x >= 0 && x < COLS) canvas[bottom][x] = '*';
                }
                for (int y = top; y <= bottom; ++y) {
                    if (y >= 0 && y < ROWS && left >= 0 && left < COLS) canvas[y][left] = '*';
                    if (y >= 0 && y < ROWS && right >= 0 && right < COLS) canvas[y][right] = '*';
                }
                break;
            }
            case OBJ_LINE: {
                int x0 = obj->x1;
                int y0 = obj->y1;
                int x1 = obj->x2;
                int y1 = obj->y2;
                int dx = abs(x1 - x0);
                int dy = abs(y1 - y0);
                int sx = x0 < x1 ? 1 : -1;
                int sy = y0 < y1 ? 1 : -1;
                int err = dx - dy;
                while (1) {
                    if (x0 >= 0 && x0 < COLS && y0 >= 0 && y0 < ROWS) {
                        canvas[y0][x0] = '*';
                    }
                    if (x0 == x1 && y0 == y1) break;
                    int e2 = err * 2;
                    if (e2 > -dy) { err -= dy; x0 += sx; }
                    if (e2 < dx) { err += dx; y0 += sy; }
                }
                break;
            }
            case OBJ_TRIANGLE: {
                GraphicObject line1 = {0, OBJ_LINE, obj->x1, obj->y1, obj->x2, obj->y2, 0, 0};
                GraphicObject line2 = {0, OBJ_LINE, obj->x2, obj->y2, obj->x3, obj->y3, 0, 0};
                GraphicObject line3 = {0, OBJ_LINE, obj->x3, obj->y3, obj->x1, obj->y1, 0, 0};
                GraphicObject lines[3] = {line1, line2, line3};
                for (int j = 0; j < 3; ++j) {
                    int x0 = lines[j].x1;
                    int y0 = lines[j].y1;
                    int x1 = lines[j].x2;
                    int y1 = lines[j].y2;
                    int dx = abs(x1 - x0);
                    int dy = abs(y1 - y0);
                    int sx = x0 < x1 ? 1 : -1;
                    int sy = y0 < y1 ? 1 : -1;
                    int err = dx - dy;
                    while (1) {
                        if (x0 >= 0 && x0 < COLS && y0 >= 0 && y0 < ROWS) {
                            canvas[y0][x0] = '*';
                        }
                        if (x0 == x1 && y0 == y1) break;
                        int e2 = err * 2;
                        if (e2 > -dy) { err -= dy; x0 += sx; }
                        if (e2 < dx) { err += dx; y0 += sy; }
                    }
                }
                break;
            }
            default:
                break;
        }
    }

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            putchar(canvas[r][c]);
        }
        putchar('\n');
    }
}

void list_objects(void) {
    if (objectCount == 0) {
        printf("No objects in the picture.\n");
        return;
    }
    printf("Current objects:\n");
    for (int i = 0; i < objectCount; ++i) {
        GraphicObject *obj = &objects[i];
        switch (obj->type) {
            case OBJ_CIRCLE:
                printf("  ID %d: Circle center=(%d,%d) radius=%d\n", obj->id, obj->x1, obj->y1, obj->radius);
                break;
            case OBJ_RECTANGLE:
                printf("  ID %d: Rectangle top-left=(%d,%d) bottom-right=(%d,%d)\n", obj->id, obj->x1, obj->y1, obj->x2, obj->y2);
                break;
            case OBJ_LINE:
                printf("  ID %d: Line from=(%d,%d) to=(%d,%d)\n", obj->id, obj->x1, obj->y1, obj->x2, obj->y2);
                break;
            case OBJ_TRIANGLE:
                printf("  ID %d: Triangle (%d,%d)-(%d,%d)-(%d,%d)\n", obj->id, obj->x1, obj->y1, obj->x2, obj->y2, obj->x3, obj->y3);
                break;
            default:
                break;
        }
    }
}

void add_object(GraphicObject obj) {
    if (objectCount >= MAX_OBJECTS) {
        printf("Cannot add more objects. Maximum reached.\n");
        return;
    }
    obj.id = nextId++;
    objects[objectCount++] = obj;
    printf("Added object with ID %d.\n", obj.id);
}

void delete_object(void) {
    if (objectCount == 0) {
        printf("No objects to delete.\n");
        return;
    }
    int id;
    printf("Enter object ID to delete: ");
    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("Invalid input.\n");
        return;
    }
    int removed = 0;
    for (int i = 0; i < objectCount; ++i) {
        if (objects[i].id == id) {
            removed = 1;
            for (int j = i; j < objectCount - 1; ++j) {
                objects[j] = objects[j + 1];
            }
            objectCount--;
            printf("Deleted object ID %d.\n", id);
            break;
        }
    }
    if (!removed) {
        printf("Object ID %d not found.\n", id);
    }
}

int read_int(const char *prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            while (getchar() != '\n');
            printf("Please enter a valid number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Value must be between %d and %d.\n", min, max);
            continue;
        }
        return value;
    }
}

void add_circle(void) {
    GraphicObject obj = {0, OBJ_CIRCLE, 0, 0, 0, 0, 0, 0};
    obj.x1 = read_int("Enter circle center X (0-79): ", 0, COLS - 1);
    obj.y1 = read_int("Enter circle center Y (0-24): ", 0, ROWS - 1);
    obj.radius = read_int("Enter radius (1-20): ", 1, 20);
    add_object(obj);
}

void add_rectangle(void) {
    GraphicObject obj = {0, OBJ_RECTANGLE, 0, 0, 0, 0, 0, 0};
    obj.x1 = read_int("Enter top-left X (0-79): ", 0, COLS - 1);
    obj.y1 = read_int("Enter top-left Y (0-24): ", 0, ROWS - 1);
    obj.x2 = read_int("Enter bottom-right X (0-79): ", 0, COLS - 1);
    obj.y2 = read_int("Enter bottom-right Y (0-24): ", 0, ROWS - 1);
    add_object(obj);
}

void add_line(void) {
    GraphicObject obj = {0, OBJ_LINE, 0, 0, 0, 0, 0, 0};
    obj.x1 = read_int("Enter start X (0-79): ", 0, COLS - 1);
    obj.y1 = read_int("Enter start Y (0-24): ", 0, ROWS - 1);
    obj.x2 = read_int("Enter end X (0-79): ", 0, COLS - 1);
    obj.y2 = read_int("Enter end Y (0-24): ", 0, ROWS - 1);
    add_object(obj);
}

void add_triangle(void) {
    GraphicObject obj = {0, OBJ_TRIANGLE, 0, 0, 0, 0, 0, 0};
    obj.x1 = read_int("Enter vertex1 X (0-79): ", 0, COLS - 1);
    obj.y1 = read_int("Enter vertex1 Y (0-24): ", 0, ROWS - 1);
    obj.x2 = read_int("Enter vertex2 X (0-79): ", 0, COLS - 1);
    obj.y2 = read_int("Enter vertex2 Y (0-24): ", 0, ROWS - 1);
    obj.x3 = read_int("Enter vertex3 X (0-79): ", 0, COLS - 1);
    obj.y3 = read_int("Enter vertex3 Y (0-24): ", 0, ROWS - 1);
    add_object(obj);
}

void show_menu(void) {
    printf("\n2D Graphics Editor Menu\n");
    printf("1. Add circle\n");
    printf("2. Add rectangle\n");
    printf("3. Add line\n");
    printf("4. Add triangle\n");
    printf("5. Delete object\n");
    printf("6. List objects\n");
    printf("7. Display picture\n");
    printf("8. Quit\n");
    printf("Choose an option: ");
}

int main(void) {
    int choice;
    printf("Simple 2D Graphics Editor using '*' and '_'\n");
    while (1) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid selection. Try again.\n");
            continue;
        }
        switch (choice) {
            case 1:
                add_circle();
                break;
            case 2:
                add_rectangle();
                break;
            case 3:
                add_line();
                break;
            case 4:
                add_triangle();
                break;
            case 5:
                delete_object();
                break;
            case 6:
                list_objects();
                break;
            case 7:
                display_canvas();
                break;
            case 8:
                printf("Exiting graphics editor.\n");
                return 0;
            default:
                printf("Unknown option. Please try again.\n");
                break;
        }
    }
    return 0;
}
