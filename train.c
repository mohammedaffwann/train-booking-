// Train reservation code 
#include <stdio.h>

struct Train {
    int id, seats;
    char name[25];
    float fare;
};

struct Ticket {
    int pnr, train_id, booked;
    char name[30];
};

int main() {
    struct Train t[5] = {
        {101,10,"Chennai Express",150},
        {102,10,"Pandian Express",200},
        {103,10,"Vaigai Express",180},
        {104,10,"Nellai Express",220},
        {105,10,"Kovai Express",170}
    };

    struct Ticket b[50] = {0};
    int choice, i, j, id, pnr, slot, found;
    int next = 1000;

    do {
        printf("\n\n--- TRAIN RESERVATION SYSTEM ---");
        printf("\n1. Train Details");
        printf("\n2. Check Availability");
        printf("\n3. Book Ticket");
        printf("\n4. Cancel Ticket");
        printf("\n5. Display Tickets");
        printf("\n6. Exit");
        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) return 0;

        switch(choice) {

        case 1:
            for(i=0;i<5;i++)
                printf("\n%d %s Fare: %.2f Seats: %d",
                t[i].id,t[i].name,t[i].fare,t[i].seats);
            break;

        case 2:
            printf("Enter Train ID: ");
            scanf("%d",&id);
            found=0;
            for(i=0;i<5;i++)
                if(t[i].id==id) {
                    printf("Available Seats: %d",t[i].seats);
                    found=1;
                    break;
                }
            if(!found) printf("Invalid Train ID!");
            break;

        case 3:
            printf("Enter Train ID: ");
            scanf("%d",&id);
            found=0;

            for(i=0;i<5;i++)
                if(t[i].id==id) {
                    found=1;
                    break;
                }

            if(!found) {
                printf("Invalid Train ID!");
                break;
            }

            if(t[i].seats==0) {
                printf("No Seats Available!");
                break;
            }

            slot=-1;
            for(j=0;j<50;j++)
                if(!b[j].booked) {
                    slot=j;
                    break;
                }

            if(slot==-1) {
                printf("Booking Limit Reached!");
                break;
            }

            b[slot].pnr=next++;
            b[slot].train_id=id;
            b[slot].booked=1;

            printf("Enter Passenger Name: ");
            scanf(" %29[^\n]",b[slot].name);

            t[i].seats--;

            printf("\nBooking Successful!");
            printf("\nPNR: %d",b[slot].pnr);
            printf("\nTrain: %s",t[i].name);
            printf("\nFare: %.2f",t[i].fare);
            break;

        case 4:
            printf("Enter PNR: ");
            scanf("%d",&pnr);
            found=0;

            for(i=0;i<50;i++)
                if(b[i].pnr==pnr && b[i].booked) {
                    b[i].booked=0;

                    for(j=0;j<5;j++)
                        if(t[j].id==b[i].train_id)
                            t[j].seats++;

                    printf("Ticket Cancelled Successfully!");
                    found=1;
                    break;
                }

            if(!found) printf("Invalid PNR Number!");
            break;

        case 5:
            found=0;
            for(i=0;i<50;i++)
                if(b[i].booked) {
                    printf("\nPNR: %d Name: %s Train ID: %d",
                    b[i].pnr,b[i].name,b[i].train_id);
                    found=1;
                }
            if(!found) printf("No Bookings Found!");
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
