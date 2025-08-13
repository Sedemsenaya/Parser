This assignment was locked Oct 15, 2023 at 11pm.
Overall Project Summary
In this multi-phase project, you will write a C++ application that reads in the courses and prerequisite structure of an academic major and responds to a number of queries. For example:

Given a course ID, list the courses that directly depend on it as a prerequisite.
Give the a course ID, provide a list of its distinct prerequisite chains. A prerequisite chain is a sequence of courses that must be taken prior to taking a given course. We are only interested in maximal prerequisite chains that are not subsets of any other chain. For example, consider CS 415. Technically, CS 415+315+215 would be a prerequisite chain for that course, but it's a subset of the longer chain CS 415+315+215+115, so we disregard it. By contrast, CS 415+315+CS 242+MATH 161 is a separate, distinct prerequisite chain for CS 415 -- it's not a subset of any other possible chain -- so it counts too. Here is more information about prerequisite chains, which you won't directly need until later phases of this project.
Given two course IDs, determine if the two courses can be taken concurrently (in the same semester) or not. Two courses can be taken concurrently if neither course appears in the other's chain of prerequisites. For example, CS 315 and CS 252 can be taken concurrently (as many of you know all too well). But CS 315 and CS 215, or CS 315 and CS 115, cannot.
Phase 1 Overview
In the first part of this project, you will read a file containing the course and prerequisite structure for a specific major. We provide you two examples, but you should be able to handle any arbitrary file with this structure. Your job is essentially to digest this file and create a map between courses and their lists of prerequisites.

This map is not going to be super-efficient for supporting all the queries we want to answer. In subsequent phases of this project, you'll translate it into a different data structure that is easier to navigate, and then you'll implement the queries.

Structure of the Input File
Applications receive and process information in many different forms. It's useful to have standard, generic formats for applications to exchange information with each other. One of the most popular data encoding languages that is used for this purpose is JavaScript Object Notation (JSON). An overwhelming majority of web applications -- such as Facebook, Google, Instagram, Reddit, etc. -- that provide their data to users via a web interface (Application Developer Interface --- API) use JSON to encode their information. For example, Google Maps has a web interface that accepts two physical addresses and provides turn-by-turn directions from one to the other in JSON format. Here is a greatly truncated sample of that Google Maps JSON data.Download sample of that Google Maps JSON data.

THIS IS REALLY IMPORTANT!!! While we are using JSON because it's a clean, useful, industry-relevant file format, the input files you'll use are written in a very restricted subset of the full JSON standard. The task we'll be asking you to do is very different -- and much simpler -- than the generic task of JSON parsing. If you start this project by googling "C++ how to parse JSON," you will waste a bunch of time, and you will not learn what you need to learn. Understand the specifics of the input file structure you're responsible for, which is MUCH simpler than the full JSON standard, and think through how to parse that specific structure using the resources we have given you.

An important concept in computer science is the notion of a key-value data structure or database, where you perform lookup based on the key -- a student ID, a social security number, a name, etc. -- and get back a value: the information associated with that key. For example, you could have a data structure or database where the key is your student ID and the value is your entire transcript.

The JSON format uses key-value pairs as building blocks. A list of key-value pairs is called a JSON object. Here is an example of a JSON Object that your project might be expected to process:

{
    "CS 115": [ ],
    "CS 215": ["CS 115"],
    "CS 242": ["CS 115", "MATH 161"],
    "CS 479": [ "CS 315" ],
    "CS 315": [ "CS 215", "CS 242", "CS 210"],
    "CS 460": [ "CS 252", "CS 315"],
    "CS 370": [ "CS 215" ],
    "CS 252": [ "CS 215", "CS 242" ],
    "CS 355": [ "CS 215" ]
}
The syntax rules are rather strict. An Object begins with an open curly brace and ends with a close curly brace. Unless the Object is empty, there are a number of key-value pairs between the two braces. Each key-value pair is separated from the next one by a comma.

Here is an example of a key-value pair, where "CS 479" is the key and its value is [ "CS 315" ].

 "CS 479": [ "CS 315" ]
A key-value pair starts with a doubly-quoted string (the key), followed by a colon, followed by the value for the key.  In the JSON input files that we use for this project, the value associated with each key is an array of strings, separated by commas.

If whitespace appears inside a quoted string (e.g. "CS 115"), you need to preserve it. Otherwise, whitespace is for readability only and is not syntactically relevant. For example, this JSON object is structurally identical to the previous one:

{"CS 115":[],"CS 215":["CS 115"],"CS 242":["CS 115","MATH 161"],"CS 479":["CS 315"],"CS 315":["CS 215","CS 242","CS 210"]"CS 460":[ "CS 252","CS 315"]"CS 370":["CS 215"]"CS 252":["CS 215","CS 242"]"CS 355":["CS 215"]}
Finally, just as mathematical sets represent unordered collections of objects with no duplicates, the key-value pairs within a JSON object may appear in any order, and the keys should be distinct.

Tokens, Tokenizers, and Parsers
For this project, you will use a software architecture that is commonly used to write compilers and interpreters. Two of the specialized modules that are deployed in these applications are called Tokenizer and Parser. 

The Tokenizer
A tokenizer is a module that is responsible for reading the input and breaking it up into what is called tokens -- sequences of consecutive characters that form the building blocks of the input. For example, a C++ compiler breaks up the following line of code:

int main(int argc, char *argv[]) {
into the following tokens:

int -- a string whose value is int
main -- a string whose value is main
( -- open parenthesis
int -- a string whose value is int
argc -- a string whose value is argc
, -- a comma
char -- a string whose value is char
* -- an asterisk
argv -- a string whose value is argv
[ -- an open square bracket.
] -- a close secure bracket.
) -- a close parenthesis 
{ -- an open curly brace
The tokenizer moves through the input character by character, looking for the next token (meaningful unit of text). If the tokenizer has currently processed up to the "m" in main, here is what happens when we ask it for the next token:

'm': Cool, a letter. Looks like this is the beginning of a string. Let me remember it and move on to the next character.
'a': More string! My string so far is "ma." Let's check out the next character.
'i': OK, so "mai".. Got it. Continuing...
'n': "main" so far. Keep going...
'(': EEK that's not part of a variable or function name! So my complete token is "main", and I'm going to back up in the input so that next time I'm asked for a token, I read the '(' again and deal with it separately.
The next time we ask for a token, the tokenizer will return the '('.

Notice that the tokenizer isn't fooled by whitespace or the lack thereof. ALSO notice that different file formats will have different kinds of tokens. For example, you could never have the word main appear in your input files unless it was in quotes. This is one of several reasons why using a generic JSON parser is a terrible idea for this project.

Decisions of where a token begins and ends are not always easy to make. Therefore, having a specialized module for tokenizing is a good way to isolate that complexity from the rest of the application.

A tokenizer for this project, given the following lines of input:

{
   "CS 115": [ ],
   "CS 215": ["CS 115"],
creates the following tokens.

{  -- an open curly brace
CS 115 -- a quoted string whose value is CS 115
: -- a colon
[ -- an open square bracket
] -- a close square bracket
, -- a comma
CS 215 -- a quoted string whose value is CS 215
: -- a colon
[ -- an open square bracket
CS 115 -- a quoted string whose value is CS 115
] -- a close square bracket
The tokenizer only needs to know how to break up the input. It does not concern itself with what order they should appear in or what they mean.

The Token class defines the tokens that are valid for this project. If the Tokenizer hits something in the input that it cannot convert to a valid Token, it should follow the procedure explained in the .hpp description of getToken to print an error message and exit the program. Here is just one example of an input that cannot be tokenized:

{
"CS 115": [ ],
"CS 215": ["CS 115" ?
The question mark is not inside a quoted string, and it's not one of the handful of symbols (curly braces, brackets, etc.) used in the structure of a JSON object. So the Tokenizer should follow the instructions to error out at this point, regardless of what follows the ? in this file.

The Parser
A parser is another specialized unit. Its job is to determine whether a sequence of tokens makes sense (are syntactically correct) and if so, to build an internal representation of tokens that is helpful to the rest of the program. The following is the internal representation of the tokens that we have seen so far in the above snippet:

A small map for CS 115 and CS 215

 

As you can imagine, the tokenizer and the parser have to communicate with one another in order for the parser to do its job. They use a datatype that we call Token for this purpose. The parser repeatedly asks the tokenizer to read the next token. Once it has it, it determines whether it is a token that makes sense at that point or not, and if so, it adds them to the substructures that it is building.

For example, after having seen the following tokens:

{ -- an open curly brace
CS 115 -- a quoted string whose value is CS 115
: -- a colon
[ -- an open square bracket
] -- a close square bracket
It knows that it has already identified the first key-value pair and adds it to a larger structure, a map. Prior to adding this pair to the map, the map is empty.

 

The map after CS 115 substructure has been added to it.

And after it reads the following tokens, it extends the existing structure to include CS 215, shown below:

, -- a comma
CS 215 -- a quoted string whose value is CS 215
: -- a colon
[ -- an open square bracket
CS 115 -- a quoted string whose value is CS 115
] -- a close square bracket
A small map for CS 115 and CS 215

The STL map is a key-value data structure -- that is, you look up a key, and it gives you back the values. We will learn about efficient ways to implement this type of data structure later in the course. For this first project, your keys will be the course IDs as strings ("CS 115"), and the values will be vectors of their prerequisite course IDs, also stored as strings.

Your parser has an STL map as a member variable -- it should not create a new map as a local variable in any of its member functions. Its job is to read keys, create and populate vectors for their prerequisites, and insert each key-value pair into the jsonObject map as it is processed. Here are some resources on STL maps:

The gentlest overview -- reads like a human wrote it, not like a manualLinks to an external site.
A more authoritative reference with some code examplesLinks to an external site.
A reference focused on two ways to do the insert operation specificallyLinks to an external site.
Parsers: The fine print
It is possible for a file consisting of valid tokens to be invalid at the parsing stage. To take a simple example:

{
"CS 115": [ [
Open brackets are a totally valid token, but that last one is not expected at this point in the file! When you encounter an unexpected token, follow the procedure described in Parser.hpp to print an error message and exit the program.

You should also detect duplicate keys and exit with error if you find one. For example, this is an error:

{
"CS 115": [ ],
...more stuff...
"CS 115":
It doesn't matter whether the duplicate keys have the same or different values associated with them. It's an error either way.

Phase 1 Project Structure
You will write your solution to this project in phases. In the first phase, your solution will contain three classes:

Tokenizer -- this class is responsible for breaking up characters of the input file into tokens and delivering each token to the Parser upon request.
Parser -- this class repeatedly gets tokens from the Tokenizer for a token, makes sure that the tokens form syntactically correct substructures, and builds an internal representation of the tokens that is more suited for further processing -- this is the STL map.
Token -- this class is used to facilitate the communication between the Parser and the Tokenizer. This class has been provided for you.
From a mathematical graph theory perspective, the map you build in this phase is called an adjacency list: for each course, what are its immediate prerequisites? In the next phase, we convert this adjacency list into a graph that allows us to more efficiently navigate chains of prerequisites. We then direct our queries at that graph.

Support files 
Here is a CLion project Download Here is a CLion projectthat includes a template for the three classes that make up this phase of the project -- Token, Tokenizer, and Parser. Your job is to complete the implementation of the member functions of Tokenizer and Parser. We have also included a main file to test your solution to this phase. You are encouraged to write additional test functions in main.cpp as you build your solution step by step. However, before you submit your final code, please make sure that you are not calling any of those tests and that the PRINT_TOKENS constant is reset to false. The only output should come from the code we initially provided.

None of your Tokenizer or Parser member functions should print anything other than error messages. If you are able to successfully process the input file and build a map, those modules should be completely silent. Remove any output statements you used in debugging.

Here is the expected output when running our main function on a correctly implemented parser and using the CS JSON file as input. The order in which your lines of the output appear might be different than ours. That is fine. But, the contents of the lines should be identical. That is, if you sorted the lines of output in alphabetical order, your version and our version should be 100% identical.

The parser created this prerequisite map:
CS 115: 
CS 210: CS 115
CS 215: CS 115
CS 242: CS 115, MATH 161
CS 252: CS 215, CS 242
CS 315: CS 215, CS 210, CS 242
CS 330: CS 315
CS 340: CS 215, CS 252
CS 349: CS 315
CS 351: CS 215, CS 252
CS 355: CS 215
CS 360: CS 315
CS 365: CS 215, CS 252, CS 210
CS 370: CS 215
CS 375: CS 215, MATH 161
CS 390: 
CS 391: CS 215
CS 415: CS 315
CS 425: CS 315
CS 450: CS 252, CS 315
CS 454: CS 315
CS 460: CS 252, CS 315
CS 470: CS 315, CS 370
CS 479: CS 315
CS 480: CS 315
MATH 161: 
Where to start
You should start writing the necessary code for the getToken function of the Tokenizer. To test it, you can set the PRINT_TOKENS constant in the main file to true.

The following is the first 20 lines of the output when you do that and use csbs.json as the input file:

{
CS 479
:
[
CS 315
]
,
CS 391
:
[
CS 215
]
,
CS 460
:
[
CS 252
,
CS 315
]
What to turn in
Make sure that you read the Collaboration Policy and the Academic Integrity Policy that has been provided to you in the course syllabus. In addition, you should read the "Projects" section of the syllabus for more information about how to package your solution and what to include in it.

Store all your files in a directory, zip the directory, and upload it to Canvas. Be sure to include a README.txt as required by the course syllabus.

Do not, under any circumstances, email your solution to us.

How we test your solution
Suppose that the name of the zip file that you have submitted is MySolution.zip and that it is the zip of a folder called MySolution. We test your program by copying your MySolution.zip to blue, navigating to the directory containing that zip file, and running these commands:

unzip MySolution.zip
cd MySolution
g++ -Wall -std=c++20 *.cpp -o parser.x
./parser.x nameOfAJSONFileInThisDirectory
A few notes...

Even though we will use our own input JSON files, please include yours in the project directory you submit.
The command that we use assumes that all .cpp files are part of your solution. Make sure that the directory that you submit only contains .cpp and .hpp files that should be compiled into your solution.
Please make sure that you are able to run your program as above on blue.cs before you submit your solution.
