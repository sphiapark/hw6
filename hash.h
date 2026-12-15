
#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };

    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }

    // Hash function entry point
    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};

        int end = static_cast<int>(k.length());

        // Process groups of up to 6 characters from right to left
        for(int i = 4; i >= 0 && end > 0; i--)
        {
            int start = end - 6;

            if(start < 0){
                start = 0;
            }

            // Convert each group from base 36 to decimal
            for(int j = start; j < end; j++)
            {
                w[i] = w[i] * 36 + letterDigitToNumber(k[j]);
            }

            end = start;
        }

        // Compute the final hash value
        unsigned long long result = 0;

        for(int i = 0; i < 5; i++)
        {
            result += w[i] * rValues[i];
        }

        return result;
    }

    // Convert a-z, A-Z, and 0-9 to values 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        if(letter >= 'A' && letter <= 'Z'){
            letter = letter - 'A' + 'a';
        }

        if(letter >= 'a' && letter <= 'z'){
            return letter - 'a';
        }

        return letter - '0' + 26;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator(seed);

        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
