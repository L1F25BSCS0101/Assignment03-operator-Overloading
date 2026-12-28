#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Data {
private:
    int gb;
    int mb;
    void fix();
public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data &d) const;
    bool operator>(const Data &d) const;
    friend ostream& operator<<(ostream &out, const Data &d);
    friend istream& operator>>(istream &in, Data &d);
};

void Data::fix() {
    gb = gb + mb / 1024;
    mb = mb % 1024;
}

Data::Data(int gb, int mb) {
    this->gb = gb;
    this->mb = mb;
    fix();
}

Data Data::operator+(const Data &d) const {
    Data result(gb + d.gb, mb + d.mb);
    return result;
}

bool Data::operator>(const Data &d) const {
    int thisTotalMB = gb * 1024 + mb;
    int otherTotalMB = d.gb * 1024 + d.mb;
    return thisTotalMB > otherTotalMB;
}

ostream& operator<<(ostream &out, const Data &d) {
    out << d.gb << " GB " << d.mb << " MB";
    return out;
}

istream& operator>>(istream &in, Data &d) {
    in >> d.gb >> d.mb;
    d.fix();
    return in;
}

int main() {
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;

    // ---- Part B: write your code below this line ----
    int days;
    cout << "How many days? ";
    cin >> days;

    vector<Data> dailyUsage;
    Data total;
    Data highest;
    int highestDay = 0;

    for (int i = 0; i < days; i++) {
        Data today;
        cout << "Day " << i + 1 << " usage (GB MB): ";
        cin >> today;

        dailyUsage.push_back(today);
        total = total + today;

        if (i == 0 || today > highest) {
            highest = today;
            highestDay = i + 1;
        }
    }

    ofstream fout("usage.txt");
    if (!fout) {
        cout << "Error: could not create usage.txt" << endl;
    } else {
        for (int i = 0; i < days; i++) {
            fout << "Day " << i + 1 << ": " << dailyUsage[i] << endl;
        }
        fout << "Total: " << total << endl;
        if (days > 0)
            fout << "Highest: Day " << highestDay << endl;
        fout.close();
        cout << "Report saved to usage.txt" << endl;
    }

    // Part C: Temporarily remove 'friend' from operator<< in the class and compile.
    // Copy the FIRST compiler error shown by your own compiler on the next line.
    // Error: [PASTE YOUR COMPILER'S FIRST ERROR HERE]
    // Reason: Without friend, operator<< is treated as a non-member function that cannot access
    // Data's private gb and mb members. It cannot be made a normal member because cout is the
    // left operand in cout << object. Restore friend after recording the error.

    return 0;
}
