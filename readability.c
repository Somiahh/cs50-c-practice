#include <stdio.h>
#include <cs50.h>
#include <string.h>
#include <ctype.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);
int calculate_index(float averageletters, float averagesentences);

int main(void)
{
    //ask for text input
    string text = get_string("Text: \n");

    //calculate its letters, words and sentences
    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    //calculate average letters and sentences
    float L = ((float)letters/words)*100;
    float S = ((float)sentences/words)*100;

    //calculate index
    int index = calculate_index(L,S);

    //print index
    const int lowest_grade = 1;
    const int highest_grade = 16;

    if(index < lowest_grade)
    {
        printf("Before grade 1\n");
    }
    else if(index > highest_grade)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int count_letters(string text)
{
    int letters = 0;

    for(int i = 0, len = strlen(text); i < len; i++)
    {
        if(isalpha(text[i]))
        {
            letters += 1;
        }
    }
    return letters;
}

int count_words(string text)
{
    int words = 0;

    for(int i = 0, len = strlen(text); i < len; i++)
    {
        if(isspace(text[i]))
        {
            words += 1;
        }
    }
    return words + 1;
}

int count_sentences(string text)
{
    int sentences = 0;

    for(int i = 0, len = strlen(text); i < len; i++)
    {
        if((text[i] == '.') || (text[i] == '?') || (text[i] == '!'))
        {
            sentences += 1;
        }
    }
    return sentences;
}

int calculate_index(float averageletters, float averagesentences)
{
    int index = (0.0588 * averageletters - 0.296 * averagesentences - 15.8) + 0.5;
    return index;
}
