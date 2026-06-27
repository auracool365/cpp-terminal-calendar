#include <print>
#include <iostream>

// Leap year if divisible by 400, or divisible by 4 but not by 100
bool is_leap_year(const int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// Returns the number of days in a given month
int days_in_month(const int month, const int year) {
    switch (month) {
        case 2: return is_leap_year(year) ? 29 : 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

// Returns weekday index
int first_day_of_month(const int month, const int year) {
    std::tm date{};
    date.tm_year = year - 1900;  // years since 1900
    date.tm_mon  = month - 1;    // 0-based fix
    date.tm_mday = 1;
    std::mktime(&date);
    // Sunday (0) wraps to index 6; shifts other by one place, mon = 1, etc
    return (date.tm_wday == 0) ? 6 : date.tm_wday - 1;
}

void display_leap_year(const int year) {
    const std::time_t now = std::time(nullptr);
    const std::tm* today = std::localtime(&now);

    const int current_year = today->tm_year + 1900;
    const char* leap_year = (year < current_year) ? "was" : (year > current_year) ? "will be" : "is";
    const char* not_leap_year  = (year < current_year) ? "was not" : (year > current_year) ? "will not be"  : "is not";

    std::println("\n{} {} a leap year", year, is_leap_year(year) ? leap_year : not_leap_year);
}

int main() {
    int year;
    std::print("Enter year: ");
    std::cin >> year;

    // Today's date to be highlighted in the calendar.
    const std::time_t now = std::time(nullptr);
    std::tm* today = std::localtime(&now);

    constexpr const char* months[] = {
        "January", "February", "March",
        "April",   "May",      "June",
        "July",    "August",   "September",
        "October", "November", "December"
    };

    // Visualizing the months
    for (int month = 1; month <= 12; month++) {
        std::println("\n      {} {}", months[month - 1], year);
        std::println("Mon Tue Wed Thu Fri Sat Sun");

        const int start_day = first_day_of_month(month, year);

        // Print blank cells for the days before the 1st.
        for (int i = 0; i < start_day; ++i) {
            std::print("    ");
        }

        const int total_days = days_in_month(month, year);

        for (int day = 1; day <= total_days; ++day) {
            // verify today
            const bool is_today = year == today->tm_year + 1900 &&
                                 month == today->tm_mon + 1 &&
                                 day == today->tm_mday;

            // Spacing
            if (is_today) {
                std::string token = std::format("[{}]", day);
                std::print("{:>4}", token);
            } else {
                std::print("{:>3} ", day);
            }

            // startDay offsets the column
            if ((start_day + day) % 7 == 0) {
                std::println();
            }
        }
       std::println();
    }
    display_leap_year(year);

    std::println("\nToday's Date is {} {} {}", today->tm_mday, months[today->tm_mon], today->tm_year + 1900);
    return 0;
}