#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS_PER_MOVIE 50
#define FIRST_CLASS_PRICE 500.0
#define SECOND_CLASS_PRICE 120.0
#define BOOKING_FILE "bookings.txt"
#define SEAT_STATUS_FILE "seats.txt"

const char* showTimings[] = { "10:00 AM", "1:00 PM", "4:00 PM", "7:00 PM" };
const int totalTimings = 4;

const char* movieList[] = {
    "Avengers: Endgame", "Inception", "Interstellar", "KGF: Chapter 2", "Jailer"
};
const int totalMovies = 5;

const char* paymentMethods[] = {
    "Cash", "Credit Card", "Debit Card", "UPI"
};
const int totalPaymentMethods = 4;

struct Seat {
    int seatNumber;
    int isBooked;
    char passengerName[50];
    char movieName[100];
    char timing[20];
    float payment;
    char seatClass[20];
    char paymentMethod[30];
    char paymentDetail[50];
    struct Seat* next;
};

void showAvailableTimings() {
    printf("\nAvailable Show Timings:\n");
    for (int i = 0; i < totalTimings; i++)
        printf("%d. %s\n", i + 1, showTimings[i]);
}

void showAvailableMovies() {
    printf("\nAvailable Movies:\n");
    for (int i = 0; i < totalMovies; i++)
        printf("%d. %s\n", i + 1, movieList[i]);
}

void displaySeatMatrix(struct Seat* head) {
    for (int m = 0; m < totalMovies; m++) {
        printf("\nMovie: %s\n", movieList[m]);
        int count = 0;
        struct Seat* temp = head;
        while (temp) {
            if (strcmp(temp->movieName, movieList[m]) == 0) {
                printf("| %c ", temp->isBooked ? 'B' : 'A');
                count++;
                if (count % 10 == 0) printf("|\n");
            }
            temp = temp->next;
        }
        if (count % 10 != 0) printf("|\n");
    }
}

void updateSeatStatusFile(struct Seat* head) {
    FILE* file = fopen(SEAT_STATUS_FILE, "w");
    while (head) {
        fprintf(file, "Movie: %s | Seat %d: %s\n",
                head->movieName, head->seatNumber,
                head->isBooked ? "Booked" : "Available");
        head = head->next;
    }
    fclose(file);
}

void saveToFile(struct Seat* head) {
    FILE* file = fopen(BOOKING_FILE, "w");
    struct Seat* temp = head;
    while (temp) {
        if (temp->isBooked) {
            fprintf(file, "%d,%s,%s,%s,%s,%s,%s,%.2f\n",
                    temp->seatNumber,
                    temp->passengerName,
                    temp->movieName,
                    temp->timing,
                    temp->seatClass,
                    temp->paymentMethod,
                    temp->paymentDetail,
                    temp->payment);
        }
        temp = temp->next;
    }
    fclose(file);
    updateSeatStatusFile(head);
}

struct Seat* initializeSeatsFromFile() {
    struct Seat* head = NULL, *temp = NULL;
    for (int m = 0; m < totalMovies; m++) {
        for (int i = 1; i <= MAX_SEATS_PER_MOVIE; i++) {
            struct Seat* newSeat = (struct Seat*)malloc(sizeof(struct Seat));
            newSeat->seatNumber = i;
            newSeat->isBooked = 0;
            strcpy(newSeat->passengerName, "N/A");
            strcpy(newSeat->movieName, movieList[m]);
            strcpy(newSeat->timing, "N/A");
            strcpy(newSeat->seatClass, "N/A");
            strcpy(newSeat->paymentMethod, "N/A");
            strcpy(newSeat->paymentDetail, "N/A");
            newSeat->payment = 0.0;
            newSeat->next = NULL;

            if (!head) head = newSeat;
            else temp->next = newSeat;
            temp = newSeat;
        }
    }

    FILE* file = fopen(BOOKING_FILE, "r");
    if (file) {
        int seatNum;
        char name[50], movie[100], timing[20], seatClass[20], method[30], detail[50];
        float payment;
        while (fscanf(file, "%d,%49[^,],%99[^,],%19[^,],%19[^,],%29[^,],%49[^,],%f\n",
                      &seatNum, name, movie, timing, seatClass, method, detail, &payment) == 8) {
            struct Seat* s = head;
            while (s) {
                if (s->seatNumber == seatNum && strcmp(s->movieName, movie) == 0) break;
                s = s->next;
            }
            if (s) {
                s->isBooked = 1;
                strcpy(s->passengerName, name);
                strcpy(s->timing, timing);
                strcpy(s->seatClass, seatClass);
                strcpy(s->paymentMethod, method);
                strcpy(s->paymentDetail, detail);
                s->payment = payment;
            }
        }
        fclose(file);
    }

    updateSeatStatusFile(head);
    return head;
}

void cancelTicket(struct Seat* head, const char name[]) {
    int found = 0;
    struct Seat* temp = head;
    while (temp) {
        if (temp->isBooked && strcmp(temp->passengerName, name) == 0) {
            temp->isBooked = 0;
            strcpy(temp->passengerName, "N/A");
            strcpy(temp->timing, "N/A");
            strcpy(temp->seatClass, "N/A");
            strcpy(temp->paymentMethod, "N/A");
            strcpy(temp->paymentDetail, "N/A");
            temp->payment = 0.0;
            printf("Booking for %s cancelled (Movie: %s Seat: %d).\n", name, temp->movieName, temp->seatNumber);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No booking found for %s.\n", name);
    else
        saveToFile(head);
}

void addAndProcessBooking(struct Seat* head) {
    char name[50], movie[100], timing[20], seatClass[20], paymentMethod[30], paymentDetail[50];
    int numSeats, seatNum, timingChoice, movieChoice, classChoice, paymentChoice;
    float price, totalAmount = 0;
    int bookedSeats[MAX_SEATS_PER_MOVIE], bookedCount = 0;

    printf("Enter name: ");
    fgets(name, sizeof(name), stdin); name[strcspn(name, "\n")] = '\0';

    showAvailableMovies();
    printf("Choose a movie (1-%d): ", totalMovies);
    scanf("%d", &movieChoice); getchar();
    strcpy(movie, movieList[(movieChoice >= 1 && movieChoice <= totalMovies) ? movieChoice - 1 : 0]);

    showAvailableTimings();
    printf("Choose a show timing (1-%d): ", totalTimings);
    scanf("%d", &timingChoice); getchar();
    strcpy(timing, showTimings[(timingChoice >= 1 && timingChoice <= totalTimings) ? timingChoice - 1 : 0]);

    printf("Select Class:\n1. First Class (Rs.500)\n2. Second Class (Rs.120)\nEnter choice: ");
    scanf("%d", &classChoice); getchar();
    price = (classChoice == 1) ? FIRST_CLASS_PRICE : SECOND_CLASS_PRICE;
    strcpy(seatClass, (classChoice == 1) ? "First Class" : "Second Class");

    printf("Select Payment Method:\n");
    for (int i = 0; i < totalPaymentMethods; i++)
        printf("%d. %s\n", i + 1, paymentMethods[i]);
    printf("Enter choice: ");
    scanf("%d", &paymentChoice); getchar();
    strcpy(paymentMethod, paymentMethods[(paymentChoice >= 1 && paymentChoice <= totalPaymentMethods) ? paymentChoice - 1 : 0]);

    if (strcmp(paymentMethod, "Credit Card") == 0 || strcmp(paymentMethod, "Debit Card") == 0) {
        printf("Enter card number: ");
        fgets(paymentDetail, sizeof(paymentDetail), stdin);
        paymentDetail[strcspn(paymentDetail, "\n")] = '\0';
    } else if (strcmp(paymentMethod, "UPI") == 0) {
        printf("Enter UPI ID: ");
        fgets(paymentDetail, sizeof(paymentDetail), stdin);
        paymentDetail[strcspn(paymentDetail, "\n")] = '\0';
    } else {
        strcpy(paymentDetail, "N/A");
    }

    printf("How many seats do you want to book? ");
    scanf("%d", &numSeats); getchar();
    if (numSeats <= 0 || numSeats > MAX_SEATS_PER_MOVIE) {
        printf("Invalid number.\n");
        return;
    }

    for (int i = 0; i < numSeats;) {
        printf("Enter seat number #%d to book (1-%d): ", i + 1, MAX_SEATS_PER_MOVIE);
        scanf("%d", &seatNum); getchar();
        struct Seat* temp = head;
        while (temp) {
            if (temp->seatNumber == seatNum && strcmp(temp->movieName, movie) == 0) break;
            temp = temp->next;
        }
        if (!temp) {
            printf("Invalid seat number.\n");
        } else if (temp->isBooked) {
            printf("Seat %d for %s is already booked. Try another.\n", seatNum, movie);
        } else {
            temp->isBooked = 1;
            strcpy(temp->passengerName, name);
            strcpy(temp->timing, timing);
            strcpy(temp->seatClass, seatClass);
            strcpy(temp->paymentMethod, paymentMethod);
            strcpy(temp->paymentDetail, paymentDetail);
            temp->payment = price;
            bookedSeats[bookedCount++] = seatNum;
            totalAmount += price;
            i++;
        }
    }

    saveToFile(head);
    if (bookedCount > 0) {
        printf("\n--- Ticket Receipt ---\n");
        printf("Passenger : %s\n", name);
        printf("Movie     : %s\n", movie);
        printf("Timing    : %s\n", timing);
        printf("Class     : %s\n", seatClass);
        printf("Payment   : %s\n", paymentMethod);
        if (strcmp(paymentDetail, "N/A") != 0)
            printf("Details   : %s\n", paymentDetail);
        printf("Seats     : ");
        for (int i = 0; i < bookedCount; i++) printf("%d ", bookedSeats[i]);
        printf("\nAmount    : Rs. %.2f\n", totalAmount);
        printf("-----------------------\n");
    } else {
        printf("No seats booked.\n");
    }
}

int main() {
    struct Seat* seats = initializeSeatsFromFile();
    int choice;
    char name[50];

    do {
        printf("\n--- Movie Ticket Booking System ---\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Show Movie List\n");
        printf("4. Show Timings\n");
        printf("5. Show Seat Availability\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); getchar();

        switch (choice) {
            case 1: addAndProcessBooking(seats); break;
            case 2:
                printf("Enter name to cancel booking: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                cancelTicket(seats, name);
                break;
            case 3: showAvailableMovies(); break;
            case 4: showAvailableTimings(); break;
            case 5: displaySeatMatrix(seats); break;
            case 6: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}
