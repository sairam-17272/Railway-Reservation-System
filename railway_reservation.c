#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>
#define MAX_TRAINS 6
#define MAX_PASSENGERS 100

struct Train {
    int trainNo;
    char trainName[35], source[25], destination[25];
    int totalSeats, availSeats;
    float fare;
};
struct Passenger {
    long long pnr;
    char name[35];
    int age;
    char gender;
    int trainNo, seatNo;
    float farePaid;
    char status[15];
};
struct Train trains[MAX_TRAINS] = {
    {12723,"Telangana Express","Hyderabad","New Delhi",60,60,1450},
    {12760,"Charminar Express","Hyderabad","Chennai",50,50,980},
    {12702,"Hussainsagar Exp","Hyderabad","Mumbai",55,55,1120},
    {12785,"Kacheguda Express","Hyderabad","Bengaluru",45,45,890},
    {12806,"Janmabhoomi Express","Secunderabad","Visakhapatnam",65,65,760},
    {12724,"Dakshin Express","Hyderabad","New Delhi",50,50,1380}
};
struct Passenger passengers[MAX_PASSENGERS];
int passengerCount = 0, sortIdx[MAX_TRAINS];
long long nextPNR = 4510001001LL;

void readLine(const char *prompt, char *out, int size) {
    int c;
    printf("%s", prompt);
    if (!fgets(out, size, stdin)) exit(0);
    if (strchr(out, '\n')) out[strcspn(out,"\n")] = '\0';
    else while ((c = getchar()) != '\n' && c != EOF) {}
}
long long readNumber(const char *prompt) {
    char line[64], *end;
    readLine(prompt,line,sizeof line);
    errno = 0;
    long long n = strtoll(line,&end,10);
    if (end == line || errno) return -1;
    while (isspace((unsigned char)*end)) end++;
    return *end ? -1 : n;
}
int equalsIgnoreCase(const char *a,const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a++) != tolower((unsigned char)*b++)) return 0;
    }
    return *a == *b;
}
int findTrain(long long number) {
    for (int i=0;i<MAX_TRAINS;i++) if (trains[i].trainNo == number) return i;
    return -1;
}
int findPNR(long long pnr) {
    for (int i=0;i<passengerCount;i++) if (passengers[i].pnr == pnr) return i;
    return -1;
}
void resetOrder(void) {
    for (int i=0;i<MAX_TRAINS;i++) sortIdx[i] = i;
}
void displayTrainsByOrder(const char *heading) {
    printf("\n--- %s ---\n",heading);
    printf("%-7s %-23s %-14s %-16s %-10s %s\n",
        "TrnNo","Train Name","Source","Destination","Avail","Fare(Rs)");
    for (int i=0;i<MAX_TRAINS;i++) {
        struct Train t = trains[sortIdx[i]];
        printf("%-7d %-23s %-14s %-16s %3d/%-6d %.2f\n",
            t.trainNo,t.trainName,t.source,t.destination,t.availSeats,t.totalSeats,t.fare);
    }
}
void searchTrains(void) {
    char source[25],destination[25];
    readLine("Enter Source Station: ",source,sizeof source);
    readLine("Enter Destination Station: ",destination,sizeof destination);
    int found=0;
    for(int i=0;i<MAX_TRAINS;i++) {
        struct Train t=trains[i];
        if(equalsIgnoreCase(t.source,source)&&equalsIgnoreCase(t.destination,destination)) {
            printf("Train %d: %s | Avail Seats: %d | Fare: Rs. %.2f\n",
                t.trainNo,t.trainName,t.availSeats,t.fare);
            found=1;
        }
    }
    if(!found) puts("No direct trains found on this route.");
}
void swap(int *a,int *b) { int t=*a; *a=*b; *b=t; }
void sortByFare(void) {
    resetOrder();
    for(int i=0;i<MAX_TRAINS-1;i++) {
        int swapped=0;
        for(int j=0;j<MAX_TRAINS-1-i;j++)
            if(trains[sortIdx[j]].fare > trains[sortIdx[j+1]].fare) {
                swap(&sortIdx[j],&sortIdx[j+1]); swapped=1;
            }
        if(!swapped) break;
    }
    displayTrainsByOrder("TRAINS SORTED BY FARE (ASCENDING)");
}
void sortByNumber(void) {
    resetOrder();
    for(int i=0;i<MAX_TRAINS-1;i++) {
        int min=i;
        for(int j=i+1;j<MAX_TRAINS;j++)
            if(trains[sortIdx[j]].trainNo < trains[sortIdx[min]].trainNo) min=j;
        if(min!=i) swap(&sortIdx[i],&sortIdx[min]);
    }
    displayTrainsByOrder("TRAINS SORTED BY TRAIN NUMBER");
}
/* Find a free seat by checking confirmed bookings; cancellation can create gaps. */
int freeSeat(int trainIndex) {
    for(int s=1;s<=trains[trainIndex].totalSeats;s++) {
        int occupied=0;
        for(int i=0;i<passengerCount;i++)
            if(passengers[i].trainNo==trains[trainIndex].trainNo &&
               passengers[i].seatNo==s && !strcmp(passengers[i].status,"CONFIRMED")) {
                occupied=1; break;
            }
        if(!occupied) return s;
    }
    return -1;
}
void printTicket(struct Passenger p) {
    int ti=findTrain(p.trainNo);
    printf("PNR: %lld | Status: %s\nPassenger: %s (Age: %d, Gender: %c)\n",
        p.pnr,p.status,p.name,p.age,p.gender);
    if(ti>=0) printf("Train: %d (%s) | %s to %s\n",p.trainNo,
        trains[ti].trainName,trains[ti].source,trains[ti].destination);
    printf("Seat No: %d | Fare: Rs. %.2f\n",p.seatNo,p.farePaid);
}
void bookTicket(void) {
    if(passengerCount>=MAX_PASSENGERS) { puts("Booking record limit reached."); return; }
    int ti=findTrain(readNumber("Enter Train Number to book: "));
    if(ti<0) { puts("Invalid train number."); return; }
    if(trains[ti].availSeats<=0) { puts("No seats available."); return; }
    struct Passenger p={0};
    char gender[16];
    readLine("Enter Passenger Name: ",p.name,sizeof p.name);
    long long age=readNumber("Enter Age: ");
    readLine("Enter Gender (M/F/O): ",gender,sizeof gender);
    p.gender=(char)toupper((unsigned char)gender[0]);
    if(!p.name[0] || age<1 || age>120 || strlen(gender)!=1 || !strchr("MFO",p.gender)) {
        puts("Invalid passenger details."); return;
    }
    p.age=(int)age; p.seatNo=freeSeat(ti);
    if(p.seatNo<0) { puts("No seats available."); return; }
    p.pnr=nextPNR++; p.trainNo=trains[ti].trainNo; p.farePaid=trains[ti].fare;
    strcpy(p.status,"CONFIRMED");
    passengers[passengerCount++]=p;
    trains[ti].availSeats--;
    puts("\n=== TICKET BOOKED SUCCESSFULLY ==="); printTicket(p);
}
void checkPNR(void) {
    int i=findPNR(readNumber("Enter 10-digit PNR Number: "));
    if(i<0) puts("Invalid PNR Number."); else printTicket(passengers[i]);
}
void chart(void) {
    puts("\n--- PASSENGER RESERVATION CHART ---");
    if(!passengerCount) puts("No bookings.");
    for(int i=0;i<passengerCount;i++) {
        struct Passenger p=passengers[i];
        printf("%lld | %-20s | %d | Seat %d | Rs. %.2f | %s\n",
            p.pnr,p.name,p.trainNo,p.seatNo,p.farePaid,p.status);
    }
}
void cancelTicket(void) {
    int i=findPNR(readNumber("Enter PNR Number to cancel (0 to view chart only): "));
    if(i<0) { puts("No ticket cancelled."); chart(); return; }
    struct Passenger *p=&passengers[i];
    if(strcmp(p->status,"CONFIRMED")) puts("Ticket already cancelled.");
    else {
        strcpy(p->status,"CANCELLED");
        trains[findTrain(p->trainNo)].availSeats++;
        printf("Ticket Cancelled Successfully for PNR %lld. Seat restored.\n",p->pnr);
    }
    chart();
}
int main(void) {
    for(;;) {
        puts("\n====== RAILWAY RESERVATION SYSTEM ======\n"
             "1. View All Trains\n2. Search Trains by Source & Destination\n"
             "3. Sort Trains by Fare (Bubble Sort)\n"
             "4. Sort Trains by Train Number (Selection Sort)\n"
             "5. Book Ticket\n6. Check PNR Status\n7. Cancel Ticket & View Chart\n8. Exit");
        switch(readNumber("Enter your choice: ")) {
            case 1: resetOrder(); displayTrainsByOrder("AVAILABLE TRAIN SCHEDULE"); break;
            case 2: searchTrains(); break;
            case 3: sortByFare(); break;
            case 4: sortByNumber(); break;
            case 5: bookTicket(); break;
            case 6: checkPNR(); break;
            case 7: cancelTicket(); break;
            case 8: puts("Thank you!"); return 0;
            default: puts("Invalid choice.");
        }
    }
}
