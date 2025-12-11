#pragma once
#include <iostream>
#include <cstring>

class ucn{
    private:
        char* egn;

    public:
        ucn();
        ucn(const char*);
        
        ~ucn();
        ucn(const ucn& other);
        ucn& operator=(const ucn& other);


        int year() const;
        int month() const;
        int day() const;
        std::string region() const;

        const char* to_string() const;
        static bool is_valid_ucn(const char* str);

        bool operator==(const ucn& other) const;
        bool operator<(const ucn& other) const;

        friend std::ostream& operator<<(std::ostream& os, const ucn& ucn);
        friend std::istream& operator>>(std::istream& is,  ucn& ucn);
        
};