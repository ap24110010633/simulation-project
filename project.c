#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROOM_FILE "rooms.txt"
#define STUDENT_FILE "allocations.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Room {
    int roomNo;
    int capacity;
    int occupied;
};

struct Allocation {
    int roll;
    char name[50];
    int roomNo;
};

char currentUser[50], currentRole[10];

int loginSystem();
void mainMenu();
void adminMenu();
void wardenMenu();
void studentMenu();

void addRoom();
void displayRooms();
void searchRoom();
void updateRoom();
void deleteRoom();

void allocateRoom();
void displayAllocations();
void searchAllocation();
void deleteAllocation();

int main() {
    if (loginSystem()) mainMenu();
    else printf("\nAccess Denied.\n");
    return 0;
}

int loginSystem() {
    char u[50], p[50], fu[50], fp[50], fr[10];
    printf("===== LOGIN =====\n");
    printf("Username: ");
    scanf("%s", u);
    printf("Password: ");
    scanf("%s", p);

    FILE *fp1 = fopen(CREDENTIAL_FILE, "r");
    if (!fp1) return 0;

    while (fscanf(fp1, "%s %s %s", fu, fp, fr) == 3) {
        if (!strcmp(u, fu) && !strcmp(p, fp)) {
            strcpy(currentUser, fu);
            strcpy(currentRole, fr);
            fclose(fp1);
            return 1;
        }
    }
    fclose(fp1);
    return 0;
}

void mainMenu() {
    if (!strcmp(currentRole, "ADMIN")) adminMenu();
    else if (!strcmp(currentRole, "WARDEN")) wardenMenu();
    else studentMenu();
}

void adminMenu() {
    int ch;
    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Room\n2. Display Rooms\n3. Search Room\n4. Update Room\n5. Delete Room\n6. Logout\nEnter: ");
        scanf("%d", &ch);
        if (ch == 1) addRoom();
        else if (ch == 2) displayRooms();
        else if (ch == 3) searchRoom();
        else if (ch == 4) updateRoom();
        else if (ch == 5) deleteRoom();
        else if (ch == 6) return;
    }
}

void wardenMenu() {
    int ch;
    while (1) {
        printf("\n===== WARDEN MENU =====\n");
        printf("1. Allocate Room\n2. Display Allocations\n3. Search Allocation\n4. Delete Allocation\n5. Display Rooms\n6. Logout\nEnter: ");
        scanf("%d", &ch);
        if (ch == 1) allocateRoom();
        else if (ch == 2) displayAllocations();
        else if (ch == 3) searchAllocation();
        else if (ch == 4) deleteAllocation();
        else if (ch == 5) displayRooms();
        else if (ch == 6) return;
    }
}

void studentMenu() {
    printf("\n===== STUDENT MENU =====\n");
    printf("You can only view room allocations.\n");
    displayAllocations();
}

void addRoom() {
    struct Room r;
    FILE *fp = fopen(ROOM_FILE, "a");
    printf("\nEnter Room No: ");
    scanf("%d", &r.roomNo);
    printf("Capacity: ");
    scanf("%d", &r.capacity);
    r.occupied = 0;
    fprintf(fp, "%d %d %d\n", r.roomNo, r.capacity, r.occupied);
    fclose(fp);
}

void displayRooms() {
    struct Room r;
    FILE *fp = fopen(ROOM_FILE, "r");
    printf("\nROOM NO | CAPACITY | OCCUPIED\n");
    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3)
        printf("%d\t%d\t%d\n", r.roomNo, r.capacity, r.occupied);
    fclose(fp);
}

void searchRoom() {
    int rn, f = 0;
    struct Room r;
    FILE *fp = fopen(ROOM_FILE, "r");
    printf("Enter Room No: ");
    scanf("%d", &rn);
    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3) {
        if (r.roomNo == rn) {
            printf("\nRoom Found: %d %d %d\n", r.roomNo, r.capacity, r.occupied);
            f = 1;
            break;
        }
    }
    if (!f) printf("Room Not Found.\n");
    fclose(fp);
}

void updateRoom() {
    int rn, f = 0;
    struct Room r;
    FILE *fp = fopen(ROOM_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Room No to Update: ");
    scanf("%d", &rn);

    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3) {
        if (r.roomNo == rn) {
            printf("New Capacity: ");
            scanf("%d", &r.capacity);
            f = 1;
        }
        fprintf(temp, "%d %d %d\n", r.roomNo, r.capacity, r.occupied);
    }
    fclose(fp);
    fclose(temp);
    remove(ROOM_FILE);
    rename("temp.txt", ROOM_FILE);
    if (!f) printf("Room Not Found.\n");
}

void deleteRoom() {
    int rn, f = 0;
    struct Room r;
    FILE *fp = fopen(ROOM_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Room No to Delete: ");
    scanf("%d", &rn);

    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3) {
        if (r.roomNo != rn)
            fprintf(temp, "%d %d %d\n", r.roomNo, r.capacity, r.occupied);
        else f = 1;
    }
    fclose(fp);
    fclose(temp);
    remove(ROOM_FILE);
    rename("temp.txt", ROOM_FILE);
    if (!f) printf("Room Not Found.\n");
}

void allocateRoom() {
    struct Room r;
    struct Allocation a;
    int rn, f = 0;

    printf("Enter Roll No: ");
    scanf("%d", &a.roll);
    printf("Enter Name: ");
    scanf("%s", a.name);
    printf("Enter Room No: ");
    scanf("%d", &rn);

    FILE *fp = fopen(ROOM_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3) {
        if (r.roomNo == rn) {
            if (r.occupied < r.capacity) {
                r.occupied++;
                f = 1;
            }
        }
        fprintf(temp, "%d %d %d\n", r.roomNo, r.capacity, r.occupied);
    }
    fclose(fp);
    fclose(temp);
    remove(ROOM_FILE);
    rename("temp.txt", ROOM_FILE);

    if (!f) {
        printf("Room Full OR Not Found.\n");
        return;
    }

    FILE *fa = fopen(STUDENT_FILE, "a");
    a.roomNo = rn;
    fprintf(fa, "%d %s %d\n", a.roll, a.name, a.roomNo);
    fclose(fa);
    printf("Room Allocated Successfully.\n");
}

void displayAllocations() {
    struct Allocation a;
    FILE *fp = fopen(STUDENT_FILE, "r");
    printf("\nROLL | NAME | ROOM NO\n");
    while (fscanf(fp, "%d %s %d", &a.roll, a.name, &a.roomNo) == 3)
        printf("%d\t%s\t%d\n", a.roll, a.name, a.roomNo);
    fclose(fp);
}

void searchAllocation() {
    int rl, f = 0;
    struct Allocation a;
    FILE *fp = fopen(STUDENT_FILE, "r");
    printf("Enter Roll No: ");
    scanf("%d", &rl);
    while (fscanf(fp, "%d %s %d", &a.roll, a.name, &a.roomNo) == 3) {
        if (a.roll == rl) {
            printf("\nFound: %d %s %d\n", a.roll, a.name, a.roomNo);
            f = 1;
            break;
        }
    }
    if (!f) printf("Not Found.\n");
    fclose(fp);
}

void deleteAllocation() {
    int rl, f = 0;
    struct Allocation a;
    struct Room r;

    printf("Enter Roll No: ");
    scanf("%d", &rl);

    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("tempA.txt", "w");
    int roomToDecrement = -1;

    while (fscanf(fp, "%d %s %d", &a.roll, a.name, &a.roomNo) == 3) {
        if (a.roll == rl) {
            roomToDecrement = a.roomNo;
            f = 1;
        } else {
            fprintf(temp, "%d %s %d\n", a.roll, a.name, a.roomNo);
        }
    }
    fclose(fp);
    fclose(temp);
    remove(STUDENT_FILE);
    rename("tempA.txt", STUDENT_FILE);

    if (!f) {
        printf("Allocation Not Found.\n");
        return;
    }

    fp = fopen(ROOM_FILE, "r");
    temp = fopen("temp.txt", "w");
    while (fscanf(fp, "%d %d %d", &r.roomNo, &r.capacity, &r.occupied) == 3) {
        if (r.roomNo == roomToDecrement && r.occupied > 0)
            r.occupied--;
        fprintf(temp, "%d %d %d\n", r.roomNo, r.capacity, r.occupied);
    }
    fclose(fp);
    fclose(temp);
    remove(ROOM_FILE);
    rename("temp.txt", ROOM_FILE);

    printf("Allocation Deleted.\n");
}