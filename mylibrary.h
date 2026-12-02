#pragma once
#include <iostream>
#include <string>
#include <ctime>
#include <vector>

using namespace std;

namespace Mylib {

    // ============================================================
    //  Structures
    // ============================================================

    struct sDate
    {
        short year; 
        short month; 
        short day; 
    };

    // ============================================================
    //  Year / Month basics
    // ============================================================

    bool CheckLeapYear(short year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    short NUmberOfDayInYear(short year) {
        if (CheckLeapYear(year))
        {
            return 366;
        } else {
            return 365;
        }
    }

    short NumberOfDaysInAMonth(short year, short month) {
    
        if (month < 1 || month > 12) return 0;
        short DaysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (month == 2) ? (CheckLeapYear(year) ? 29 : 28) : DaysInMonth[month - 1];
    
    }

    bool IsLastDayInMonth(sDate date) {
        return (date.day == NumberOfDaysInAMonth(date.year, date.month));
    }
    
    bool IsLastMonthInYear(short month) {
        return (month == 12);
    }

    // ============================================================
    //  Date comparison
    // ============================================================

    bool IsDate1BeforeDate2(sDate date1, sDate date2) {
        if (date1.year != date2.year)
            return date1.year < date2.year;
    
        if (date1.month != date2.month)
            return date1.month < date2.month;
    
        return date1.day < date2.day;
    }

    // ============================================================
    //  Day of week
    // ============================================================

    short DayNumberOrder(short Year, short Month, short Day) {
        short a, y, m;
    
        a = (14 - Month) / 12;
        y = Year - a;
        m = Month + 12 * a - 2;
    
        return ((Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7);
    }
    
    string NameOfDay(short DayNumberOrder) {
        string arrDaysOfWeek[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
        return arrDaysOfWeek[DayNumberOrder];
    }

    // ============================================================
    //  System date
    // ============================================================

    sDate GetSystemDate() {
        sDate date;
        
        time_t t = time(0);
        tm* now = localtime(&t);
    
        date.year = now->tm_year + 1900; 
        date.month = now->tm_mon + 1;
        date.day = now->tm_mday;  
    
        return date;
    }

    // ============================================================
    //  Input
    // ============================================================

    short ReadNumber(string messege) {
    
        short Number;
        cout << messege;
        cin >> Number;
    
        return Number;
    }
    
    sDate ReadFullDate() {
        sDate Date;
    
        Date.year = ReadNumber("Enter a Year: ");
        Date.month = ReadNumber("Enter a Month: ");
        Date.day = ReadNumber("Enter a Day: ");
    
        return Date;
    }

    // ============================================================
    //  Increase by one day
    // ============================================================

    sDate IncreasOneDay(sDate date) {
        if (IsLastDayInMonth(date))
        {
            if (IsLastMonthInYear(date.month))
            {
                date.month = 1;
                date.day = 1;
                date.year++;
            } else {
                date.day = 1;
                date.month++;
            } 
        } else {
    
            date.day++;
        }
        
        return date;
    }

    // ============================================================
    //  Difference between dates / days remaining
    // ============================================================

    int DefferenceBetweenDats(sDate date1, sDate date2, bool IncludeEndDay = false) {
        int Days = 0;
    
        while (IsDate1BeforeDate2(date1, date2))
        {
            Days++;
            date1 = IncreasOneDay(date1);
        }
        
        return IncludeEndDay ? ++Days : Days;
    }
    
    int DaysUntilEndOfMonth(sDate date) {
        sDate DatOfTheMonth;
    
        DatOfTheMonth.day = NumberOfDaysInAMonth(date.year, date.month);
        DatOfTheMonth.month = date.month;
        DatOfTheMonth.year = date.year;
    
        return DefferenceBetweenDats(date, DatOfTheMonth, true);
    
    }
    
    short DaysUntilEndOfYear(sDate date) {
        sDate DatOfTheYear;
    
        DatOfTheYear.day = 31;
        DatOfTheYear.month = 12;
        DatOfTheYear.year = date.year;
    
        return DefferenceBetweenDats(date, DatOfTheYear, true);
    }

    // ============================================================
    //  Increase by days
    // ============================================================

    sDate IncreasxDays(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date = IncreasOneDay(date);
        }
        
        return date;
    }

    // ============================================================
    //  Increase by weeks
    // ============================================================

    sDate IncreasOneWeek(sDate date) {
    
        for (int i = 0; i < 7; i++)
        {
            date = IncreasOneDay(date);
        }
        
        return date;
    }
    
    sDate IncreasxWeek(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date = IncreasOneWeek(date);
        }
        
        return date;
    }

    // ============================================================
    //  Increase by months
    // ============================================================

    sDate IncreasOneMonth(sDate date) {
    
        if (IsLastMonthInYear(date.month))
        {
            date.month = 1;
            date.year++;
        } else {
            date.month++;
        }
        
        short DaysInCurrentMonth = NumberOfDaysInAMonth(date.year, date.month);
        
        if (date.day > DaysInCurrentMonth)
        {
            date.day = DaysInCurrentMonth;
        }
        
        return date;
    }
    
    sDate IncreasxMonth(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date = IncreasOneMonth(date);
        }
    
        return date;
    }

    // ============================================================
    //  Increase by years
    // ============================================================

    sDate IncreasOneYear(sDate date) {
    
        date.year++;
    
        if (date.month == 2 && date.day == 29 && !CheckLeapYear(date.year)) {
            date.day = 28;
        }
    
        return date;
    }
    
    sDate IncreasxYears(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date = IncreasOneYear(date);
        }
        return date;
    }
    
    sDate IncreasxYearsFaster(sDate date, int number) {
    
        date.year += number;
    
        return date;
    }

    // ============================================================
    //  Increase by decades
    // ============================================================

    sDate IncreasOneDecade(sDate date) {
    
        for (int i = 0; i < 10; i++)
        {
            date = IncreasOneYear(date);
        }
    
        return date;
    }
    
    sDate IncreasxDecade(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date = IncreasOneDecade(date);
        }
    
        return date;
    }
    
    sDate IncreasxDecadeFaster(sDate date, int number) {
    
        date.year += number * 10;
    
        return date;
    }

    // ============================================================
    //  Increase by centuries
    // ============================================================

    sDate IncreasOneCentury(sDate date) {
        
        for (int i = 0; i < 10; i++)
        {
            date = IncreasOneDecade(date);
        }
        
        return date;
    }
    
    sDate IncreasxCentury(sDate date, int number) {
    
        for (int i = 0; i < number; i++)
        {
            date =  IncreasOneCentury(date);
        }
        
        return date;
    }

    // ============================================================
    //  String Date to Date and Opposite
    // ============================================================

    vector <string> SplitString(string record, string dalim) {
        vector <string> vString;
        short pos = 0;
        string sWord;

        while ((pos = record.find(dalim)) != std::string::npos)
        {
            sWord = record.substr(0, pos);
            if (sWord != "")
            {
                vString.push_back(sWord);
            }
            record.erase(0, pos + dalim.length());
        }

        if (record != "")
        {
            vString.push_back(record);
        }
    
            return vString;
    }

    string DateToString(sDate Date)
    {
        return to_string(Date.day) + "/" + to_string(Date.month) + "/" + to_string(Date.year);
    }
    
    sDate StringToDate(string line, string seperator = "/") {
        sDate date;
        vector<string> vDateRecord = SplitString(line, seperator);
    
        if (vDateRecord.size() >= 3) {
            date.day = stoi(vDateRecord[0]);
            date.month = stoi(vDateRecord[1]);
            date.year = stoi(vDateRecord[2]);
        }
    
        return date;
    }

    // ============================================================
    //  Ways To Print Date Output By One Function
    // ============================================================

    // Find String To Replace
    string ReplaceWordInString(string str, string ToReblace, string ReplaceTo) {
        short pos = str.find(ToReblace);
        while (pos != std::string::npos)
        {
            str = str.replace(pos, ToReblace.length(), ReplaceTo);
            pos = str.find(ToReblace);
        }
        return str;
    }

    // Format String To Put Date
    string FormatDateString(sDate date, string DateFormat = "dd/mm/yyyy") {
        string FormatedDateString = DateFormat;
    
        FormatedDateString = ReplaceWordInString(FormatedDateString, "dd", to_string(date.day));
        FormatedDateString = ReplaceWordInString(FormatedDateString, "mm", to_string(date.month));
        FormatedDateString = ReplaceWordInString(FormatedDateString, "yyyy", to_string(date.year));
    
        return FormatedDateString;
    }

    void PrintDate(sDate date) {
    
        cout << "Date Day   : " << date.day << endl;
        cout << "Date Month : " << date.month << endl;
        cout << "Date Year  : " << date.year << endl;
    
        cout << "\nDate : " << date.day << " / " << date.month << " / " << date.year << endl; 
    }

}