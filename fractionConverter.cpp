#include <iostream>

using namespace std;

int main() {

    //get user input
    cout << "\nEnter a decimal as \"x.xx_xx\" with the numbers after the underscore being repeating decimals(if any):" << endl;
    string input;
    cin >> input;

    //check if the input is valid
    if(input.find('.') == string::npos) {
        cout << "Invalid input" << endl;
        return 0;
    }

    int numerator = 0;
    int denominator = 0;

    try{
        //parsing of the string
        string dString = input.substr(0, input.find('.')); //decimal string
        string nRString = input.substr(input.find('.') + 1, input.find('_') - input.find('.') - 1); //non-repeating string

        //assigning values based on the string
        int nonRepeating = stoi(dString+nRString);
        int scaleNonRepeating = pow(10, nRString.length());
        
        if(input.find('_') != string::npos) { //if repeating decimals exist
            //parsing repeating section
            string rString = input.substr(input.find('_') + 1); // repeating string

            //assign values for repeating decimals
            int repeating = stoi(rString);
            int scaleRepeating = pow(10, rString.length());

            //calculate the numerator and denominator
            numerator = (nonRepeating) * (scaleRepeating - 1) + repeating;
            denominator = scaleNonRepeating * (scaleRepeating - 1) ;
        }
        else {
            //calculate the numerator and denominator
            numerator = nonRepeating;
            denominator = scaleNonRepeating;
        }
    } catch (...) {
        cout << "Invalid input" << endl;
        return 0;
    }

    //calculate the greatest common divisor
    int a = numerator;
    int b = denominator;
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }

    //reduce the fraction
    numerator /= a;
    denominator /= a;
    
    //print result
    cout << "The fraction is: " << numerator << "/" << denominator << "\n" << endl;
    return 0;
}