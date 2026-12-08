/*

Name: Your Name

Class: CSC-142

Lab 6: Binary to Decimal Conversion

Program Description:

Reads binary numbers from BinaryIn.dat and converts

them into decimal numbers.

Pre-condition:

    BinaryIn.dat must exist and contain input data.

Post-condition:

    Binary numbers are converted and displayed.

    Invalid characters display "Bad digit on input".

*/

// Header files

#include <iostream>

#include <fstream>

using namespace std;

// Function Prototypes

// Pre-condition: line contains the characters from one binary number.

//                count contains the number of characters.

// Post-condition: Checks the input and displays the binary number

//                  and decimal equivalent or an error message.

void processLine(char line[], int count);

int main()

{

    // Local variables for main

    ifstream inFile;

    char ch;

    char line[100];

    int count = 0;

    bool started = false;

    // Open input file

    inFile.open("BinaryIn.dat");

    // Check if file opened successfully

    if (!inFile)

    {

        cout << "Could not open file." << endl;

        return 1;

    }

    // Display headings

    cout << "Binary Number\tDecimal Equivalent" << endl;

    // Read one character at a time

    while (inFile.get(ch))

    {

        // Check for end of line

        if (ch == '\n')

        {

            // Process line if it contains a number

            if (count > 0)

            {

                processLine(line, count);

            }

            // Reset variables for next line

            count = 0;

            started = false;

        }

        else if (ch != '\r')

        {

            // Ignore spaces before the binary number

            if (ch != ' ' || started)

            {

                if (count < 100)

                {

                    line[count] = ch;

                    count++;

                    started = true;

                }

            }

        }

    }

    // Process last line if file doesn't end with newline

    if (count > 0)

    {

        processLine(line, count);

    }

    // Close file

    inFile.close();

    return 0;

}

// Function to check and convert binary numbers

// Pre-condition: line contains one input line and count is its length.

// Post-condition: Displays the binary number and decimal equivalent

//                  or displays an error message.

void processLine(char line[], int count)

{

    // Local variables for processLine

    int decimal = 0;

    bool goodInput = true;

    // Check each character and convert binary to decimal

    for (int i = 0; i < count; i++)

    {

        if (line[i] == '0' || line[i] == '1')

        {

            decimal = decimal * 2 + (line[i] - '0');

        }

        else

        {

            goodInput = false;

        }

    }

    // Display results

    if (goodInput)

    {

        for (int i = 0; i < count; i++)

        {

            cout << line[i];

        }

        cout << "\t\t" << decimal << endl;

    }

    else

    {

        cout << "Bad digit on input" << endl;

    }

}