
#include <stdio.h>

struct Train {
    int id;
    char name[20];
    int seats;
    float fare;
};

struct Ticket {
    int pnr, train_id, seat;
    char name[30];
    int booked;
};

int main() {
    struct Train t[5] = {
        {101,"Chennai Express",10,150},
        {102,"Pandian Express",10,200},
        {103,"Vaigai Express",10,180},
        {104,"Nellai Express",10,220},
        {105,"Kovai Express",10,170}
    };

    struct Ticket b[50] = {0};
    int choice, i, id, pnr, k = 0, next = 1000;

    do {
        printf("\n--- TRAIN RESERVATION ---");
        printf("\n1. Train Details");
        printf("\n2. Check Availability");
        printf("\n3. Book Ticket");
        printf("\n4. Cancel Ticket");
        printf("\n5. Display Tickets");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
        case 1:
            for(i=0;i<5;i++)
                printf("\n%d %s Fare: %.2f Seats: %d",
                t[i].id,t[i].name,t[i].fare,t[i].seats);
            break;

        case 2:
            printf("Enter Train ID: ");
            scanf("%d",&id);
            for(i=0;i<5;i++)
                if(t[i].id==id)
                    printf("Available seats: %d",t[i].seats);
            break;

        case 3:
            printf("Enter Train ID: ");
            scanf("%d",&id);
            for(i=0;i<5;i++) {
                if(t[i].id==id && t[i].seats>0) {
                    b[k].pnr=next++;
                    b[k].train_id=id;
                    b[k].booked=1;
                    printf("Enter Passenger Name: ");
                    scanf(" %29[^\n]",b[k].name);
                    t[i].seats--;
                    printf("Booking Successful!");
                    printf("\nPNR: %d",b[k].pnr);
                    printf("\nFare: %.2f",t[i].fare);
                    k++;
                    break;
                }
            }
            break;

        case 4:
            printf("Enter PNR: ");
            scanf("%d",&pnr);
            for(i=0;i<k;i++) {
                if(b[i].pnr==pnr && b[i].booked) {
                    b[i].booked=0;
                    for(int j=0;j<5;j++)
                        if(t[j].id==b[i].train_id)
                            t[j].seats++;
                    printf("Ticket Cancelled!");
                    break;
                }
            }
            break;

        case 5:
            for(i=0;i<k;i++)
                if(b[i].booked)
                    printf("\nPNR:%d Name:%s Train:%d",
                    b[i].pnr,b[i].name,b[i].train_id);
            break;

        case 6:
            printf("Thank You!");
            break;

        default:
            printf("Invalid Choice!");
        }
    } while(choice!=6);

    return 0;
}
