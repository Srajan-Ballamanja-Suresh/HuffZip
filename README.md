# HuffZip
A simple archiving program

## License
[![CC BY-NC-ND 4.0][cc-by-nc-nd-shield]][cc-by-nc-nd]

This work is licensed under a [Creative Commons Attribution-NonCommercial-NoDerivatives 4.0 International License][cc-by-nc-nd].

[cc-by-nc-nd]: https://creativecommons.org/licenses/by-nc-nd/4.0/
[cc-by-nc-nd-shield]: https://shields.io

## What is it?
A command-line project to compress text-files into smaller archives that can then be decompressed. Implemented using Huffman Codes.

#### Description:
This CS50 final project is a command-line tool in C that compresses and decompresses text files using Huffman coding. You can run it with -e to turn a .txt file into a smaller .s file with my own custom header and formatting, -d to turn a .s file back into text, and -0 to see debug details. 
First, it counts how often each character appears in the file and sorts them using the table.c helper file. 
Next, it uses a linked list to build a Huffman tree that gives shorter bit codes to common characters and longer codes to rare ones using the tree.c helper file. 
It generates huffman codes for each unique character using the code.c helper file.
Finally, it saves the frequency table at the start of the file, packs the bit codes into bytes using the file.c helper file.
Decoding also works in a similar way.

## Video Demo:  [video]
[video]: https://youtu.be/e4NcrNhdmkI

## Learn more about it on: [thoughts]

[thoughts]: https://srajan-ballamanja-suresh.github.io/2026/12/22/HuffZip.html