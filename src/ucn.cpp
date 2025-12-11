#include <iostream>
#include <stdexcept>
#include "ucn.h"

ucn::ucn(){
    egn = new char[11];
    strcpy(egn, "0000000000");
}

ucn::ucn(const char* str) {
    if (!is_valid_ucn(str)) {
        throw std::invalid_argument("Invalid UCN");
    }

    egn = new char[11];               
    std::strcpy(egn, str);            
}

ucn::~ucn() {
    delete[] egn;
    egn = nullptr;
}

ucn::ucn(const ucn& other) {
    egn = new char[11];
    std::strcpy(egn, other.egn);
}

ucn& ucn::operator=(const ucn& other) {
    if (this != &other) {
        delete[] egn;
        egn = new char[11];
        std::strcpy(egn, other.egn);
    }
    return *this;
}

int ucn::year() const {

    int year = (egn[0] - '0') * 10 + (egn[1] - '0');
    int month = (egn[2] - '0') * 10 + (egn[3] - '0');

    if (month >= 1 && month <= 12){
        return 1900 + year;
    } 
    else if (month >= 21 && month <= 32) {
        return 1800 + year;
    } 
    else if (month >= 41 && month <= 52) {
        return 2000 + year;
    } 

    return -1;
}

int ucn::month() const {
    int month = (egn[2] - '0') * 10 + (egn[3] - '0');

    if (month >= 1 && month <= 12) {
        return month;;
    } 
    else if (month >= 21 && month <= 32) {
        return month - 20;
    } 
    else if (month >= 41 && month <= 52) {
        return month - 40;
    }

    return -1;
}

int ucn::day() const {
    int day = (egn[4] - '0') * 10 + (egn[5] - '0');
    return day;
} 

std::string ucn::region() const {

    int region_number = (egn[6] - '0') * 100 + (egn[7] - '0') * 10 + (egn[8] - '0');

    if(region_number >= 0 && region_number <= 43) {
        return "Blagoevgrad";
    }
    else if(region_number >= 44 && region_number <= 93) {
        return "Burgas";
    }
    else if(region_number >= 94 && region_number <= 139) {
        return "Varna";
    }
    else if(region_number >= 140 && region_number <= 169) {
        return "Veliko Tarnovo";
    }
    else if(region_number >= 170 && region_number <= 183) {
        return "Vidin";
    }
    else if(region_number >= 184 && region_number <= 217) {
        return "Vratsa";
    }
    else if(region_number >= 218 && region_number <= 233) {
        return "Gabrovo";
    }
    else if(region_number >= 234 && region_number <= 281) {
        return "Kurdjali";
    }
    else if(region_number >= 282 && region_number <= 301) {
        return "Kustendil";
    }
    else if(region_number >= 302 && region_number <= 319) {
        return "Lovech";
    }
    else if(region_number >= 320 && region_number <= 341) {
        return "Montana";
    }
    else if(region_number >= 342 && region_number <= 377) {
        return "Pazardjik";
    }
    else if(region_number >= 378 && region_number <= 395) {
        return "Pernik";
    }
    else if(region_number >= 396 && region_number <= 435) {
        return "Pleven";
    }
    else if(region_number >= 436 && region_number <= 501) {
        return "Plovdiv";
    }
    else if(region_number >= 502 && region_number <= 527) {
        return "Razgrad";
    }
    else if(region_number >= 528 && region_number <= 555) {
        return "Ruse";
    }
    else if(region_number >= 556 && region_number <= 575) {
        return "Silistra";
    }
    else if(region_number >= 576 && region_number <= 601) {
        return "Sliven";
    }
    else if(region_number >= 602 && region_number <= 623) {
        return "Smolyan";
    }
    else if(region_number >= 624 && region_number <= 721) {
        return "Sofia-city";
    }
    else if(region_number >= 722 && region_number <= 751) {
        return "Sofia-district";
    }
    else if(region_number >= 752 && region_number <= 789) {
        return "Stara Zagora";
    }
    else if(region_number >= 790 && region_number <= 821) {
        return "Dobrich";
    }
    else if(region_number >= 822 && region_number <= 843) {
        return "Targovishte";
    }
    else if(region_number >= 844 && region_number <= 871) {
        return "Haskovo";
    }
    else if(region_number >= 872 && region_number <= 903) {
        return "Shumen";
    }
    else if(region_number >= 904 && region_number <= 925) {
        return "Yambol";
    }
    else if(region_number >= 926 && region_number <= 999) {
        return "Other/Unknown";
    }

    return "Unknown";
}

bool ucn::is_valid_ucn(const char* str) {
    
    if (std::strlen(str) != 10) {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }

    int year = (str[0] - '0') * 10 + (str[1] - '0');
    int month = (str[2] - '0') * 10 + (str[3] - '0');
    int day = (str[4] - '0') * 10 + (str[5] - '0');
    int region_number = (str[6] - '0') * 100 + (str[7] - '0') * 10 + (str[8] - '0');
    int control_digit = str[9] - '0';

    
    if (year < 0 || year > 99) {
        return false;
    }

    
    if (month < 1 || (month > 12 && month < 21) || (month > 32 && month < 41) || month > 52) {
        return false;
    }

    
    if (day < 1 || day > 31) {
        return false;
    }
    if (month == 2) {

        int year;
        if (month >= 1 && month <= 12) {
            year = 1900 + year;
        } 
        else if (month >= 21 && month <= 32) {
            year = 1800 + year;
        } 
        else if (month >= 41 && month <= 52) {
            year = 2000 + year;
        } 

        bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if(leap == true) {
            if (day < 1 || day > 29) return false;
        }
        else {
            if (day < 1 || day > 28) return false;
        } 
    }
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
        if (day < 0 || day > 31) return false; 
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        if (day < 0 || day > 30) return false;
    }

    
    if (region_number < 0 || region_number > 999) {
        return false;
    }
    

    if (control_digit < 0 || control_digit > 9) {
        return false;
    }
    else {
        int weights[] = {2, 4, 8, 5, 10, 9, 7, 3, 6};
        int sum = 0;

        for (int i = 0; i < 9; i++) {
            sum += (str[i] - '0') * weights[i];
        }
        int calculated_check = sum % 11;

        if (calculated_check == 10) {
            calculated_check = 0;
        }
         
        if (calculated_check != control_digit){
            return false;
        } 
    }
    
    return true;
}

const char* ucn::to_string() const {
    return egn;
}

std::ostream& operator<<(std::ostream& os, const ucn& egn) {
    return os << egn.to_string();
}

std::istream& operator>>(std::istream& is, ucn& egn) {
    std::string input;
    is >> input;

    try {
        egn = ucn(input.c_str());
    } 
    catch (const std::invalid_argument& e) {
        is.setstate(std::ios::failbit);
    }

    return is;
}

bool ucn::operator==(const ucn& other) const {
    return std::strcmp(egn, other.egn) == 0;
}

bool ucn::operator<(const ucn& other) const {
    return std::strcmp(egn, other.egn) < 0;
}