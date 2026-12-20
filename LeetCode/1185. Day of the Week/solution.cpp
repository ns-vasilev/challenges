/*

1185. Day of the Week

Given a date, return the corresponding day of the week for that date.

The input is given as three integers representing the day, month and year respectively.

Return the answer as one of the following values {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}.

Note: January 1, 1971 was a Friday.

Example 1:

Input: day = 31, month = 8, year = 2019
Output: "Saturday"

Example 2:

Input: day = 18, month = 7, year = 1999
Output: "Sunday"

Example 3:

Input: day = 15, month = 8, year = 1993
Output: "Sunday"

Constraints:

The given dates are valid dates between the years 1971 and 2100.

*/

class Solution {
private:
    bool is_leap_year(int year) {
        return (year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0));
    }
public:
    string dayOfTheWeek(int day, int month, int year) {
        std::vector<std::string> weekdays = {
            "Sunday", "Monday", "Tuesday",
            "Wednesday", "Thursday", "Friday", "Saturday"
        };

        std::vector<int> days_in_month = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        int days = 0;
        
        for (int y = 1971; y < year; y++) {
            days += is_leap_year(y) ? 366 : 365;
        }

        if (is_leap_year(year)) {
            days_in_month[1] = 29;
        }

        for (int m = 0; m < month - 1; m++) {
            days += days_in_month[m];
        }

        days += day - 1;
        
        return weekdays[(days + 5) % 7];
    }
};