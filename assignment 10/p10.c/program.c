#include <stdio.h>
#include <time.h>

// Function to check if a given year is a leap year (Gregorian calendar rules)
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Function to find the day of the week for the 1st of a given month (0 = Sun, 6 = Sat)
int getFirstDayOfMonth(int year, int month) {
    struct tm t = {0};
    t.tm_year = year - 1900; // Years since 1900
    t.tm_mon = month;        // Months since January (0-11)
    t.tm_mday = 1;           // 1st day of the month

    mktime(&t);              // Normalizes the structure and fills tm_wday
    return t.tm_wday;
}

int main() {
    int year;
    const char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    printf("Enter the year: ");
    scanf("%d", &year);

    // Adjust February days if it is a leap year
    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    printf("\n================ CALENDAR FOR %d ================\n", year);

    for (int m = 0; m < 12; m++) {
        printf("\n  --------------- %s %d ---------------\n", months[m], year);
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        int startDay = getFirstDayOfMonth(year, m);

        // Print leading spaces for the first week
        for (int space = 0; space < startDay; space++) {
            printf("     ");
        }

        // Print all days of the month
        for (int day = 1; day <= daysInMonth[m]; day++) {
            printf("%5d", day);

            // Move to the next line after Saturday
            if ((day + startDay) % 7 == 0) {
                printf("\n");
            }
        }
        printf("\n");
    }

    return 0;
}
