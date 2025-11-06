#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

string trimLeadingZeros(const string &s) {
    int i = 0;
    while (i < (int)s.size() - 1 && s[i] == '0') i++;
    return s.substr(i);
}
bool isValidDouble(const string &str) {
    if (str.empty()) return false;

    int i = 0;
    if (str[i] == '+' || str[i] == '-') i++;
    bool hasDigitsBefore = false, hasDigitsAfter = false;
    bool decimal = false;
    for (; i < (int)str.size(); i++) {
        if (str[i] == '.') {
            if (decimal) return false;
            decimal = true;
        } else if (isdigit(str[i])) {
            if (!decimal) hasDigitsBefore = true;
            else hasDigitsAfter = true;
        } else {
            return false;
        }
    }
    if (decimal && (!hasDigitsBefore || !hasDigitsAfter)) {
        return false;
    }
    if (!decimal && !hasDigitsBefore) return false;

    return true;
}

void normalize(const string &s, string &sign, string &intPart, string &fracPart) {
    int i = 0;
    sign = "+";
    if (s[i] == '+' || s[i] == '-') {
        sign = (s[i] == '-') ? "-" : "+";
        i++;
    }
    string rest = s.substr(i);
    size_t dot = rest.find('.');
    if (dot == string::npos) {
        intPart = rest;
        fracPart = "";
    } else {
        intPart = rest.substr(0, dot);
        fracPart = rest.substr(dot + 1);
    }
    intPart = trimLeadingZeros(intPart);

}
string addIntegerStrings(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int carry = 0, i = 0;
    string res = "";
    while (i < (int)a.size() || i < (int)b.size() || carry) {
        int x = (i < (int)a.size() ? a[i] - '0' : 0);
        int y = (i < (int)b.size() ? b[i] - '0' : 0);
        int sum = x + y + carry;
        carry = sum / 10;
        res.push_back((sum % 10) + '0');
        i++;
    }
    reverse(res.begin(), res.end());
    return res;
}
string subtractIntegerStrings(string a, string b) {
    while (b.size() < a.size()) b = "0" + b;
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int carry = 0;
    string res = "";
    for (int i = 0; i < (int)a.size(); i++) {
        int x = a[i] - '0' - carry;
        int y = b[i] - '0';
        if (x < y) {
            x += 10;
            carry = 1;
        } else carry = 0;
        res.push_back((x - y) + '0');
    }
    reverse(res.begin(), res.end());
    return trimLeadingZeros(res);
}
int compareMagnitude(string aInt, string aFrac, string bInt, string bFrac) {
    if (aInt.size() != bInt.size()) return aInt.size() > bInt.size() ? 1 : -1;
    if (aInt != bInt) return aInt > bInt ? 1 : -1;
    if (aFrac != bFrac) return aFrac > bFrac ? 1 : -1;
    return 0;
}
string addStrings(string s1, string s2) {
    string sign1, aInt, aFrac, sign2, bInt, bFrac;
    normalize(s1, sign1, aInt, aFrac);
    normalize(s2, sign2, bInt, bFrac);
    size_t maxFrac = max(aFrac.size(), bFrac.size());
    while (aFrac.size() < maxFrac) aFrac += "0";
    while (bFrac.size() < maxFrac) bFrac += "0";
    string resultSign = "+";
    string resFrac, resInt;
    if (sign1 == sign2) {
        string sumFrac = addIntegerStrings(aFrac, bFrac);
        size_t carry = 0;
        if (sumFrac.size() > maxFrac) {
        carry = 1;
        sumFrac.erase(sumFrac.begin());
        }
        resFrac = sumFrac;
        resInt = addIntegerStrings(aInt, bInt);
        if (carry) resInt = addIntegerStrings(resInt, "1");
        resultSign = sign1;
    } else {
        int cmp = compareMagnitude(aInt, aFrac, bInt, bFrac);
        if (cmp == 0) return "0";

        if (cmp < 0) {
            swap(aInt, bInt);
            swap(aFrac, bFrac);
            resultSign = sign2;
        } else resultSign = sign1;

        if (aFrac < bFrac) {
            aInt = subtractIntegerStrings(aInt, "1");
            aFrac = addIntegerStrings(aFrac, string(aFrac.size(), '9'));
            aFrac = addIntegerStrings(aFrac, "1");
        }
        resFrac = subtractIntegerStrings(aFrac, bFrac);
        resInt = subtractIntegerStrings(aInt, bInt);
    }
    while (!resFrac.empty() && resFrac.back() == '0') resFrac.pop_back();
    if (resInt == "") resInt = "0";
    string result = (resultSign == "-" && resInt != "0" ? "-" : "") + resInt;
    if (!resFrac.empty()) result += "." + resFrac;
    return result;
}
int main(int argc, char *argv[]) {
    if (argc != 2) {
        cout << "Usage: ./calc <filename>\n";
        return 1;
    }
    ifstream fin(argv[1]);
    if (!fin) {
        cout << "Error: could not open file.\n";
        return 1;
    }
    string a, b;
    while (fin >> a >> b) {
        if (!isValidDouble(a)) {
            cout << a << " is invalid.\n";
            continue;
        }
        if (!isValidDouble(b)) {
            cout << b << " is invalid.\n";
            continue;
        }
        cout << addStrings(a, b) << "\n";
    }
}

