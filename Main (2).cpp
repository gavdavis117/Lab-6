/*
Gavin Davis
Computer Science
Lab 6: Binary to Decimal Conversion
12/1/26

There is only one binary number per input line, but an arbitrary number of blanks can
precede the number. The program must read the binary numbers one character at a
time. As each character is read, the program multiplies the total decimal value by 2 and
adds either a 1 or 0, depending on the input character. The program should check for
bad data; if it encounters anything except a 1 or 0, it should output the message “Bad
digit on input.” The maximum number of spaces that could exist between any two digits
of a binary number in the input file will be one, in which case, the binary digit would be
considered bad. The output for this program should be to the screen and not an output
file. In order to read in one character at a time, you will need to use the cin.get
command. When you have completed this lab, upload a copy of the .cpp file called
Lab6.cpp and BinaryIn.dat to GitHub. Make sure to use proper comments (including
pre/post conditions) and coding technique
*/

#include <iostream>
#include <fstream>
using namespace std;

// Function Prototypes

/*                            
 Pre-condition: line contains the characters from one input line. count contains the number of characters.\
 Post-condition: Checks the input and displays the binary number  and decimal equivalent or an error message.
*/

//takes binary number, checks it, converts to a decimal and displays results
void processLine(char line[], int count); 

/*
Function: processLine
Pre-condition:
Line contains one input line. Count contains the number of characters.
 Post-condition:
 Displays the binary number and decimal equivalent or displays an error message.
*/

void processLine(char line[], int count) 

{
    //keeps track of converted decimals values
    int decimal = 0;                    

    // start by assuming input is valid, if character other than 0 or 1 is found turns to false
    bool goodInput = true;             

    //go through input one character at a time, loop continues until every character is checked
    for (int i = 0; i < count; i++)    

    {
        //check if the current character is 1 or 0
        if (line[i] == '0' || line[i] == '1') 

        {
            //convert binary number into decimal 
            decimal = decimal * 2 + (line[i] - '0'); 

        }

        else                           

        {
            //if character is not 0 or 1, sets this to false and  decimal answer will not be displayed
            goodInput = false;          

        }

    }

    
    // after checking all characters, chooses what to display
    if (goodInput)                   
    {
        //print the original binary number, loop displays each character stored in array
        for (int i = 0; i < count; i++) 

        {

            cout << line[i];            

        }
        // Display converted decimal answer, with correct spacing for columns
        cout << "\t\t" << decimal << endl; 

    }
    // Runs if an invalid character was found
    else                              

    {
        // Displays the error message if invalid character found
        cout << "Bad digit on input" << endl; 

    }

}


int main()
{

    // Variable declarations

    // used to open BinaryIn.dat
    ifstream inFile;

    //Holds one character at a time from the file
    char ch;

    //Stores the characters for one binary number
    char line[100];

    //keeps track of how many characters are stored.
    int count = 0;

    //tracks if the binary number has started
    bool started = false;

    // Open input file with binary numbers
    inFile.open("BinaryIn.dat");

    //checks  to see if file can open
    if (!inFile)
    {

        cout << "Could not open file." << endl;

        return 1;

    }


    //show the two coluns that will contain the binary number and decimal equivilent
    cout << "Binary Number\tDecimal Equivalent" << endl;


    //read one file character at a time
    // the loop continues as long as another character can be read
    while (inFile.get(ch))
    {
        //check if the current binary number is finished
        if (ch == '\n')

        {
            //only process the line if at least one character was stored
            if (count > 0)

            {
                //send stored characters and their count to check and convert number
                processLine(line, count);

            }

            //reset count so next number starts at position 0
            count = 0;

            //reset started so leading spaces on the next line are ignored
            started = false;

        }

        else

        {
            //ignore spaces before the first binary digit
            //once started is true spaces are stored so processline() can identify invalid characters
            if (ch != ' ' || started)

            {
                //make sure there is room in storage
                if (count < 100)

                {
                    //store the current character in the next
                    line[count] = ch;
                    
                    //increase count so the next character uses the next position
                    count++;

                    //binary numnber has now started.
                    started = true;

                }

            }

        }

    }

    
    if (count > 0)                      // Checks if any characters remain after reading the file

    {
        processLine(line, count);       // Processes the final binary number

    }

    // Close input file

    inFile.close();                     // Closes the file when finished

    return 0;

}
