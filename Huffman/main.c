#include <stdio.h>
#include <string.h>
#include "huffman.h"

int main()
{
    char line[500];

    while(1)
    {
        fgets(line, sizeof(line), stdin);

        if(strncmp(line, "add", 3) == 0)
        {
            char character;
            int frequency;

            sscanf(
                line,
                "add %c %d",
                &character,
                &frequency
            );

            add_frequency(
                character,
                frequency
            );
        }

        else if(strncmp(line, "calc", 4) == 0)
        {
            calculate_huffman();
        }

        else if(strncmp(line, "print", 5) == 0)
        {
            print_codes();
        }

        else if(strncmp(line, "cod", 3) == 0)
        {
            char text[300];

            sscanf(line + 4, "%s", text);

            encode(text);
        }

        else if(strncmp(line, "dec", 3) == 0)
        {
            char bits[1000];

            sscanf(line + 4, "%s", bits);

            decode(bits);
        }

        else if(strncmp(line, "clear", 5) == 0)
        {
            clear_table();
        }

        else if(strncmp(line, "exit", 4) == 0)
        {
            break;
        }
    }

    clear_table();

    return 0;
}