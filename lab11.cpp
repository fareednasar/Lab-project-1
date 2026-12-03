// // // // ///#include <iostream>
// // // // #include <string>
// // // // using namespace std;

// // // // int main() {
// // // //     string sentence, word;

// // // //     cout << "Enter a string: ";
// // // //     getline(cin, sentence);

// // // //     cout << "Enter a word to search in string: ";
// // // //     cin >> word;

// // // //     int sLen = 0, wLen = 0;
// // // //     for (int i = 0; sentence[i] != '\0'; i++) {
// // // //         sLen++;
// // // //     }
// // // //     for (int i = 0; word[i] != '\0'; i++) {
// // // //         wLen++;
// // // //     }

// // // //     bool found = false;

// // // //     for (int i = 0; i <= sLen - wLen; i++) {
// // // //         bool match = true;

// // // //         for (int j = 0; j < wLen; j++) {
// // // //             if (sentence[i + j] != word[j]) {
// // // //                 match = false;
// // // //                 break;
// // // //             }
// // // //         }

// // // //         // Check word boundaries (start/end of string or spaces)
// // // //         bool validStart = (i == 0 || sentence[i - 1] == ' ');
// // // //         bool validEnd = (i + wLen == sLen || sentence[i + wLen] == ' ');

// // // //         if (match && validStart && validEnd) {
// // // //             found = true;
// // // //             break;
// // // //         }
// // // //     }

// // // //     if (found) {
// // // //         cout << "Word found!" << endl;
// // // //     } else {
// // // //         cout << "Word not found!" << endl;
// // // //     }

// // // //     return 0;
// // // // }

// // // #include <iostream>
// // // #include <string>
// // // using namespace std;

// // // int main() {
// // //     string s, word = "", longest = "";
// // //     getline(cin, s);

// // //     int wLen = 0, maxLen = 0;

// // //     for (int i = 0; s[i] != '\0'; i++) {
// // //         if (s[i] != ' ') {
// // //             word += s[i];
// // //             wLen++;
// // //             if (wLen > maxLen) {
// // //                 maxLen = wLen;
// // //                 longest = word;
// // //             }
// // //         } else {
// // //             word = "";
// // //             wLen = 0;
// // //         }
// // //     }

// // //     cout << longest << endl;
// // //     return 0;
// // // }

// // #include <iostream>
// // #include <string>
// // using namespace std;

// // int main() {
// //     string s;
// //     cout << "Enter a string to reverse: ";
// //     getline(cin, s);

// //     int start = 0;

// //     for (int i = 0; ; i++) {
// //         if (s[i] == ' ' || s[i] == '\0') {
// //             for (int j = i - 1; j >= start; j--) {
// //                 cout << s[j];
// //             }
// //             if (s[i] == ' ') {
// //                 cout << ' ';
// //                 start = i + 1;
// //             }
// //         }
// //         if (s[i] == '\0') {
// //             break;
// //         }
// //     }

// //     cout << endl;
// //     return 0;
// // }
// #include <iostream>
// #include <string>
// using namespace std;

// int main() {
//     string s;
//     cout << "Enter a string: ";
//     getline(cin, s);

//     for (int i = 0; s[i] != '\0'; i++) {
//         // Check if s[i] already appeared earlier in s
//         bool seenBefore = false;
//         for (int j = 0; j < i; j++) {
//             if (s[j] == s[i]) {
//                 seenBefore = true;
//                 break;
//             }
//         }

//         if (!seenBefore) {
//             // Count occurrences of s[i] across the string
//             int count = 0;
//             for (int k = 0; s[k] != '\0'; k++) {
//                 if (s[k] == s[i]) {
//                     count++;
//                 }
//             }
//             cout << s[i] << " : " << count << endl;
//         }
//     }

//     return 0;
// }

#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter a sentence: ";
    getline(cin, s);

    int spaces = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ') {
            spaces++;
        }
    }

    int totalWords = spaces + 1;
    int targetWord = (totalWords + 1) / 2; // 1-based middle word index

    int currentWord = 1;
    cout << "Middle word: ";

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ') {
            currentWord++;
        } else if (currentWord == targetWord) {
            cout << s[i];
        }
    }

    cout << endl;
    return 0;
}