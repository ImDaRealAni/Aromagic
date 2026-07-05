#pragma once

enum class Element : uint8_t
{
    H = 1,
    He = 2,
    Li = 3,
    Be = 4,
    B = 5,
    C = 6,
    N = 7,
    O = 8,
    Fe = 26

    /*
     * The rest of the elements will be added later.
     *
     * At the moment, enough for simple molecules to be modeled
     * is implemented to validate functionality of the program.
     *
     * Soon, elements common in most simple and complex
     * organic molecules will be added, followed by the
     * rest of the elements.
     */
};

/*
 * Will be determined if such code will be necessary later.

#include <string>


// Plain old data consisting of element properties.
struct ElementProperties
{
    std::string name, abbreviation;

    short valence;
    float weight;
};

class Element
{
public:
    static ElementProperties GetProperties(Elements element);
};

*/
