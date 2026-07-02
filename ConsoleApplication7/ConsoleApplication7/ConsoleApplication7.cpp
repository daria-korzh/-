#include <iostream>
#include <Windows.h>
#include <cctype>

using namespace std;

bool isZnak(char c)
{
    return c == '.' || c == ',' || c == '!' || c == '?' ||
        c == ';' || c == ':' || c == '(' || c == ')' ||
        c == '"' || c == '-';
}

int main()
{
    /*for (int i = 0; i < 255; i++)
        cout << i << " " << (char)i << endl;*/

   SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int N = 1000;
    char text[N];
    char result[N];

    cout << "Введите текст:\n";
    cin.getline(text, N);

    int j = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = text[i];

      
        if (c >= 'A' && c <= 'Z')
            c += 32;

        else if (c >= 192 && c <= 223)
            c += 32;

        else if (c == 168)
            c = 184;

        if (isspace(c))
        {
            if (j > 0 &&
                result[j - 1] != ' ' &&
                !isZnak(result[j - 1]))
            {
                result[j++] = ' ';
            }
        }
        else if (isZnak(c))
        {
            while (j > 0 && result[j - 1] == ' ')
                j=j-1;

            result[j++] = c;

            while (isspace((unsigned char)text[i + 1]))
                i=i+1;

            if (text[i + 1] != '\0')
                result[j++] = ' ';
        }
        else
        {
            result[j++] = c;
        }
    }

    while (j > 0 && result[j - 1] == ' ')
        j=j-1;

    result[j] = '\0';

    cout << "Результат: ";
    cout << result << endl;

    return 0;
}