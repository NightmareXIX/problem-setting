#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

char opp(char c) {
    return char('a' + 'z' - c);
}

char randLetter() {
    return char('a' + rnd.next(26));
}

int makeEven(int x, int low = 2) {
    if (x < low) x = low;
    if (x % 2) x--;
    if (x < low) x = low;
    return x;
}

int makeOdd(int x, int low = 1) {
    if (x < low) x = low;
    if (x % 2 == 0) x--;
    if (x < low) x = low;
    return x;
}

string buildRandomString(int n, int qPercent = 25) {
    string s(n, '?');
    for (int i = 0; i < n; i++) {
        if (rnd.next(100) < qPercent) s[i] = '?';
        else s[i] = randLetter();
    }
    return s;
}

string buildAllQ(int n) {
    return string(n, '?');
}

string buildPureValidEven(int n) {
    string s(n, '?');
    for (int i = 0; i < n / 2; i++) {
        char c = randLetter();
        s[i] = c;
        s[n - 1 - i] = opp(c);
    }
    return s;
}

string maskValidString(string s, int bothQ = 15, int leftQ = 20, int rightQ = 20) {
    int n = (int)s.size();
    for (int i = 0; i < n / 2; i++) {
        int x = rnd.next(100);
        if (x < bothQ) {
            s[i] = '?';
            s[n - 1 - i] = '?';
        } else if (x < bothQ + leftQ) {
            s[i] = '?';
        } else if (x < bothQ + leftQ + rightQ) {
            s[n - 1 - i] = '?';
        }
    }
    return s;
}

string buildValidMaskedEven(int n) {
    return maskValidString(buildPureValidEven(n), 15, 20, 20);
}

string buildForcedEven(int n) {
    string s = buildPureValidEven(n);
    for (int i = 0; i < n / 2; i++) {
        int x = rnd.next(100);
        if (x < 45) s[i] = '?';
        else if (x < 90) s[n - 1 - i] = '?';
    }
    return s;
}

string buildInvalidEven(int n) {
    string s = buildPureValidEven(n);

    int bad = rnd.next(n / 2);
    char left = s[bad];
    char need = opp(left);

    char wrong = randLetter();
    while (wrong == need) wrong = randLetter();
    s[n - 1 - bad] = wrong;

    for (int i = 0; i < n / 2; i++) {
        if (i == bad) continue;
        int x = rnd.next(100);
        if (x < 10) {
            s[i] = '?';
            s[n - 1 - i] = '?';
        } else if (x < 20) {
            s[i] = '?';
        } else if (x < 30) {
            s[n - 1 - i] = '?';
        }
    }

    return s;
}

string buildAlphabetBlocksEven(int n) {
    string s(n, '?');
    for (int i = 0; i < n / 2; i++) {
        char c = char('a' + (i % 26));
        s[i] = c;
        s[n - 1 - i] = opp(c);
    }

    for (int i = 0; i < n / 2; i++) {
        int x = rnd.next(100);
        if (x < 12) {
            s[i] = '?';
            s[n - 1 - i] = '?';
        } else if (x < 24) {
            s[i] = '?';
        } else if (x < 36) {
            s[n - 1 - i] = '?';
        }
    }
    return s;
}

void addCase(vector<string>& cases, int& sumN, const string& s) {
    cases.push_back(s);
    sumN += (int)s.size();
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = (argc > 1 ? atoi(argv[1]) : 0);
    int maxSum = (argc > 2 ? atoi(argv[2]) : 200000);
    int maxT = (argc > 3 ? atoi(argv[3]) : 1000);

    vector<string> cases;
    int sumN = 0;

    auto remaining = [&]() {
        return maxSum - sumN;
    };

    if (mode == 100) {
        vector<string> hard = {
            "?",
            "a",
            "z",
            "??",
            "az",
            "za",
            "aa",
            "ab",
            "mn",
            "nm",
            "a?",
            "?z",
            "?a",
            "????",
            "ab?a",
            "abyz",
            "zzzz",
            "abc",
            "??????",
            "a?y?",
            "m??n"
        };
        for (const string& s : hard) addCase(cases, sumN, s);
    }
    else if (mode == 8) {
        int n = makeEven(maxSum);
        addCase(cases, sumN, buildAllQ(n));
        if (sumN < maxSum) addCase(cases, sumN, "?");
    }
    else if (mode == 9) {
        int n = makeEven(maxSum);
        addCase(cases, sumN, buildValidMaskedEven(n));
    }
    else if (mode == 10) {
        int n = makeEven(maxSum);
        addCase(cases, sumN, buildInvalidEven(n));
    }
    else if (mode == 11) {
        int n1 = makeEven(max(2, maxSum * 2 / 3));
        n1 = min(n1, makeEven(maxSum));
        addCase(cases, sumN, buildAlphabetBlocksEven(n1));

        while (remaining() >= 2 && (int)cases.size() < maxT) {
            int lim = min(remaining(), 2000);
            int n = rnd.next(2, lim);
            if (rnd.next(100) < 70) n = makeEven(n);
            if (n < 1 || n > remaining()) break;

            int kind = rnd.next(4);
            if (kind == 0) {
                addCase(cases, sumN, buildAllQ(n));
            } else if (kind == 1) {
                if (n % 2) n--;
                if (n >= 2) addCase(cases, sumN, buildValidMaskedEven(n));
            } else if (kind == 2) {
                if (n % 2) n--;
                if (n >= 2) addCase(cases, sumN, buildInvalidEven(n));
            } else {
                addCase(cases, sumN, buildRandomString(n, 30));
            }
        }
    }
    else {
        while (remaining() > 0 && (int)cases.size() < maxT) {
            int rem = remaining();
            int n = 1;

            if (mode == 7) {
                n = rnd.next(1, min(rem, 4));
            } else if (mode == 0) {
                n = rnd.next(1, min(rem, 20));
            } else if (mode == 1) {
                n = rnd.next(1, min(rem, 5000));
            } else if (mode == 2) {
                n = rnd.next(1, min(rem, 5000));
            } else if (mode == 3) {
                if (rem == 1) n = 1;
                else n = makeOdd(rnd.next(1, min(rem, 5000)));
            } else if (mode == 4 || mode == 5 || mode == 6) {
                if (rem < 2) break;
                n = makeEven(rnd.next(2, min(rem, 5000)));
            } else {
                n = rnd.next(1, rem);
            }

            if (n < 1 || n > rem) break;

            string s;

            if (mode == 0 || mode == 1) {
                int kind = rnd.next(6);
                if (kind == 0) s = buildRandomString(n, 30);
                else if (kind == 1) s = buildAllQ(n);
                else if (kind == 2) {
                    if (n % 2 == 0) s = buildValidMaskedEven(n);
                    else s = buildRandomString(n, 25);
                } else if (kind == 3) {
                    if (n % 2 == 0) s = buildInvalidEven(n);
                    else s = buildRandomString(n, 25);
                } else if (kind == 4) {
                    if (n % 2 == 0) s = buildForcedEven(n);
                    else s = buildRandomString(n, 25);
                } else {
                    s = buildRandomString(n, 10);
                }
            }
            else if (mode == 2) {
                s = buildAllQ(n);
            }
            else if (mode == 3) {
                s = buildRandomString(n, 35);
            }
            else if (mode == 4) {
                if (rnd.next(100) < 25) s = buildAllQ(n);
                else s = buildValidMaskedEven(n);
            }
            else if (mode == 5) {
                s = buildInvalidEven(n);
            }
            else if (mode == 6) {
                s = buildForcedEven(n);
            }
            else if (mode == 7) {
                int kind = rnd.next(5);
                if (kind == 0) s = buildAllQ(n);
                else if (kind == 1) s = buildRandomString(n, 50);
                else if (kind == 2 && n % 2 == 0) s = buildValidMaskedEven(n);
                else if (kind == 3 && n % 2 == 0) s = buildInvalidEven(n);
                else s = buildRandomString(n, 15);
            }
            else {
                s = buildRandomString(n, 25);
            }

            addCase(cases, sumN, s);
        }
    }

    if (cases.empty()) {
        cases.push_back("?");
    }

    cout << (int)cases.size() << '\n';
    for (const string& s : cases) {
        cout << (int)s.size() << '\n';
        cout << s << '\n';
    }

    return 0;
}