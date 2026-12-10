Reflection : Problem solving and tradeoffs with Capstone project.

I have very much enjoyed the complexity and design-though-process in this project. I essentially created my own project from my own ideas and impetus, brought to life rapidly through ai assistance.

However, there were a lot of challenges and obstacles I ran into, some expected and other a surprise.

For instance, in my original algorithm and compile skeleton, for simplicity, I only wanted the program to have a single `User` class, and no other classes. The tradeoff is that there are less classes/modules to manage on the pro side, but on the cons side much more liternaless has to clogg up the main() func. After a few revisions, I realized that mayber a user and admin class -- since I now had an admin user -- would be better, and 2 classes is manageable.

But, I then reconsidered and due to the small capstone demo nature of this proof project, I decided not to implement separate user classes, nor use inheritance (Admin would have inherited from User).

One thing I found was similar to the old 'measure twice, cut once' addage in construction work, the more detailed and thohthful you create your blueprint/algorithm, the more quickly and accurately an AI assistant can generate the code.

I was also surpised at how fast Google AI Studio (Gemini) was. It made me think of an analogy ... some ais are like hound dogs -- you better give it right scent and point it in the right direction. If you do it will find your target fast. If you don't, it will get close to your target, but miss the mark very fast.

... blah blah ... 

Design projects always have problem solving and tradeoffs involved. Usually you have a basic idea of what you want to accomplish. Early on I thought an election simulator might be a fun final project. When I started to initially conceive of how the program should work, on a very basic level, that was the first problem-solving task of this project ... blay ...

Another problem solving I did how many parties should there be and what were there names? I thought it best, and most sensitive and sensible didn't want to use any actual party names, so I decided on something that fun and in the realm of fictional characters. Another problem I considered in program design was naming conventions -- I was sure I was going to use UPPER SNAKE CASE for constants (eg, `VOTER_BASE_TOTAL`), but I could have used any of a number of a few other case choices for function names and variable names. I was sure I wanted the variables to be different from the function name formatting, could have been camel case, pascal case, lower snake case ... but I chose ... in the end...

Final example. After I provided a strong final blueprint, supporting docs, context, and a structured prompt, Gemini still wasn't ready to generate the code. She had a lot of questions/requests for clarification from me. After I consider and addressed each one, she really just took off and rapidly generated me a full program, because thats what the instructors prompt #2 on p 9 of the capstone guide pdf instructs. One of the things she asked me about before she could generate the full code was whether I wanted a single page, or multiple CPP/h files. Originall I wanted a single file because I can upload that to an AI assistant for review and analysis easier than having to manually upload multiple files. However, thye downside of a single file is that in a large program it gets very complex and seemingly less organized and user friendly, even though its the same code. Takes more time to locate what you are after in a 14-pg doc that 5 1-4pg docs, for example, as long as the secondary files to the main() are well named ... After seeing the final structure ai recommended, which included about 4 or 5 classes , one new one being a whole class for messages /error text .. I thought that was a great design decisiong that AI recommended.

... [some conclusion]