#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

bool isDigit(char c) { return (c >= '0' && c <= '9'); }

bool isValidDouble(const string &s) {
    if (s.empty()) return false;
    int i = 0, n = s.size();
    if (s[i] == '+' || s[i] == '-') i++;
    bool hasDigitsBeforeDot = false, hasDigitsAfterDot = false, hasDot = false;
    for (; i < n; i++) {
        if (s[i] == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else if (isDigit(s[i])) {
            if (!hasDot) hasDigitsBeforeDot = true;
            else hasDigitsAfterDot = true;
        } else return false;
    }
    if (hasDot) return (hasDigitsBeforeDot && hasDigitsAfterDot);
    return hasDigitsBeforeDot;
}

string stripLeadingZeros(const string &num) {
    int i = 0;
    while (i < (int)num.size() - 1 && num[i] == '0') i++;
    return num.substr(i);
}

string addStrings(string a, string b) {
    string result = "";
    int carry = 0;
    int i = a.size() - 1;
    int j = b.size() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        carry = sum / 10;
        result += (sum % 10) + '0';
    }
    reverse(result.begin(), result.end());
    return stripLeadingZeros(result);
}

void equalizeDecimals(string &a, string &b) {
    size_t apos = a.find('.');
    size_t bpos = b.find('.');
    int adec = 0, bdec = 0;
    if (apos != string::npos) adec = a.size() - apos - 1;
    if (bpos != string::npos) bdec = b.size() - bpos - 1;
    if (apos == string::npos) { a += '.'; adec = 0; }
    if (bpos == string::npos) { b += '.'; bdec = 0; }
    while (adec < bdec) { a += '0'; adec++; }
    while (bdec < adec) { b += '0'; bdec++; }
}

string trimDecimal(string num) {
    size_t pos = num.find('.');
    if (pos == string::npos) return num;
    while (!num.empty() && num.back() == '0') num.pop_back();
    if (!num.empty() && num.back() == '.') num.pop_back();
    return num;
}

string addDoubles(string a, string b) {
    bool negA = false, negB = false;
    if (a[0] == '-') { negA = true; a = a.substr(1); }
    if (b[0] == '-') { negB = true; b = b.substr(1); }
    equalizeDecimals(a, b);
    a.erase(remove(a.begin(), a.end(), '.'), a.end());
    b.erase(remove(b.begin(), b.end(), '.'), b.end());
    string sum = addStrings(a, b);
    size_t decCount = 0;
    if (a.find('.') != string::npos) {
        decCount = a.size() - a.find('.') - 1;
    }
    if (decCount > 0 && decCount < sum.size()) {
        sum.insert(sum.end() - decCount, '.');
    }
    sum = trimDecimal(sum);
    if (negA && negB) sum = "-" + sum;
    return sum;
}

int main() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename;
    ifstream infile(filename);
    if (!infile.is_open()) {
        cout << "Error: Could not open file." << endl;
        return 1;
    }
    string a, b;
    int lineNum = 1;
    while (infile >> a >> b) {
        cout << "Line " << lineNum++ << ": " << a << " + " << b << " => ";
        if (!isValidDouble(a)) { cout << "Invalid number: " << a << endl; continue; }
        if (!isValidDouble(b)) { cout << "Invalid number: " << b << endl; continue; }
        cout << addDoubles(a, b) << endl;
    }
    infile.close();
    return 0;
}
