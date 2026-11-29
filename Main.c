#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Vehicle {
    int id;
    char name[50];
    float capacity;
};

struct Trip {
    int id;
    char driver[50], start[50], end[50];
    float distance, fuel;
};

struct Vehicle *v = NULL;
struct Trip *t = NULL;
int vc = 0, tc = 0;

int find(int id) {
    for (int i = 0; i < vc; i++)
        if (v[i].id == id) return i;
    return -1;
}

float efficiency(int id) {
    float d = 0, f = 0;
    for (int i = 0; i < tc; i++)
        if (t[i].id == id) {
            d += t[i].distance;
            f += t[i].fuel;
        }
    return f ? d / f : 0;
}

void addVehicle() {
    v = realloc(v, (vc + 1) * sizeof(*v));
    printf("ID: ");
    scanf("%d", &v[vc].id);
    printf("Name: ");
    scanf(" %49[^\n]", v[vc].name);
    printf("Capacity: ");
    scanf("%f", &v[vc].capacity);
    vc++;
}

void addTrip() {
    int id;
    printf("Vehicle ID: ");
    scanf("%d", &id);

    if (find(id) == -1) {
        printf("Vehicle not found!\n");
        return;
    }

    t = realloc(t, (tc + 1) * sizeof(*t));
    t[tc].id = id;

    printf("Driver: ");
    scanf(" %49[^\n]", t[tc].driver);
    printf("Start: ");
    scanf(" %49[^\n]", t[tc].start);
    printf("End: ");
    scanf(" %49[^\n]", t[tc].end);
    printf("Distance: ");
    scanf("%f", &t[tc].distance);
    printf("Fuel: ");
    scanf("%f", &t[tc].fuel);
    tc++;
}

void display() {
    for (int i = 0; i < vc; i++)
        printf("\n%d %s %.2f kg %.2f km/l",
        v[i].id, v[i].name, v[i].capacity,
        efficiency(v[i].id));
}

void route() {
    char s[50], e[50];
    float d = 0, f = 0;
    printf("Start: ");
    scanf(" %49[^\n]", s);
    printf("End: ");
    scanf(" %49[^\n]", e);

    for (int i = 0; i < tc; i++)
        if (!strcmp(t[i].start, s) &&
            !strcmp(t[i].end, e)) {
            d += t[i].distance;
            f += t[i].fuel;
        }

    printf("Distance: %.2f km\nFuel: %.2f L\nEfficiency: %.2f km/l\n",
           d, f, f ? d / f : 0);
}

void cost() {
    int id;
    float d, p, e;
    printf("Vehicle ID: ");
    scanf("%d", &id);
    e = efficiency(id);
    if (!e) {
        printf("No data!\n");
        return;
    }
    printf("Distance and fuel price: ");
    scanf("%f %f", &d, &p);
    printf("Fuel: %.2f L\nCost: Rs. %.2f\n", d / e, d / e * p);
}

void rank() {
    for (int i = 0; i < vc - 1; i++)
        for (int j = 0; j < vc - i - 1; j++)
            if (efficiency(v[j].id) < efficiency(v[j+1].id)) {
                struct Vehicle x = v[j];
                v[j] = v[j+1];
                v[j+1] = x;
            }
    display();
}

void best() {
    float max = -1;
    int b = -1;
    float c;
    printf("Required capacity: ");
    scanf("%f", &c);
    for (int i = 0; i < vc; i++)
        if (v[i].capacity >= c && efficiency(v[i].id) > max) {
            max = efficiency(v[i].id);
            b = i;
        }
    if (b == -1) printf("No suitable vehicle!\n");
    else printf("Best: %s (%.2f km/l)\n", v[b].name, max);
}

int main() {
    int ch;
    do {
        printf("\n1.Add Vehicle 2.Add Trip 3.Display");
        printf("\n4.Route Analysis 5.Cost 6.Rank");
        printf("\n7.Best Vehicle 8.Exit\nChoice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addVehicle(); break;
            case 2: addTrip(); break;
            case 3: display(); break;
            case 4: route(); break;
            case 5: cost(); break;
            case 6: rank(); break;
            case 7: best(); break;
            case 8: break;
            default: printf("Invalid choice!\n");
        }
    } while (ch != 8);

    free(v);
    free(t);
    return 0;
}