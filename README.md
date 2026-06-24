Phase 1: Basic threading with race conditions

-Demonstrates banking transactions within shared memory without protection of mutual exclusion
-Personal struggles on implementation: finding the best way to get the threads to overlap
-To test values and scenarios, tester must change values of the 3 #define values in phase1.c this manipulates the amount of transactions, threads, and accounts at usage in runtime.

-Approach: due to reading-to-learn versus doing-to-learn it took a minute to get back in the groove of terminal coding, and at some point I even found myself having to look up syntax to help me print
out my double value in a sentence since %d works with integers and not doubles. After getting into a groove I found myself running into an issue during testing, I kept having getting the same results,
after staring at the screen a while I found that the issue came from the rand() function not being as random as I thought it was, this is when I really started to utilize the tips given for this
project because being a java developer, I just assumed that rand() would continue to give me random values, but instead I needed to add one line of code to give my rand() it's consistent randomness.
After this was fixed my only other issue was not being able to get a race condition that resulted in wrong answers, I could see the threads overlapping each other but it wasn't enough to get the 
outcomes to be incorrect, this was when I did a bit of research and found that my choice to choose longer and longer sleep times and experiment with more threads and less accounts  wasn't going to fix
my issue and that I should consider seperating my algorithm functions. This is when I created a temporary variable as a buffer value to seperate my addition from my setting of a new balance. Once this
was implemented, I saw the completion of Phase1.c


Phase 2: Mutex-protected version of phase 1
-Demonstrates banking transactions within shared memory with the protection of mutual exclusion
-Personal struggles on implementation: most optimal places in code for mutex locks
-Works the same as phase1 except you'll ALWAYS be presented with correct answers

-Approach: I knew this phase would take much less time since it was simply adding a mutex to phase1.c but I did run into a deadlock... I ran into a deadlock when trying to add the error check which I
found out was due to the code trying to implement a lock right before the exiting of the thread. After figuring out that the positioning of the error check mattered that much I then found out that I
was still getting wrong answers with my mutex and it was because I had THAT lock in the wrong place as well. After pulling out a whiteboard and logically writing out what was happening in my code
I found that I was locking my code after two or more threads have already made temporary values based off a balance (the shared memory) that only one thread should've had access to at a time. After
this finding I moved the placement of my locks in BOTH my deposit and withdrawal code and then came to a completed phase2.c


Phase 3: Deadlock demonstration
Demonstrates an unsuccessful bank transfer between two accounts that result in a deadlock.
Personal Struggles: Syntax correctness was the biggest thing once I put together that the transfer function was taking the place of the deposit/withdraw function.

-Approach: I went in trying to find a way to take the provided code and merge it into the deposit/withdraw function. I then noticed that the transfer function is a whole function of its own.
I didn't notice that at first, so since I had noticed this new information, I then completely ridded of the teller funciton, which I found out the hard way was too much code to delete. After I put
together the transfer function, this was when I realized how important certain pieces of the teller function was, so this was when I realized the teller function and the transfer function had two
HUGE difference and that was that the transfer function has arguments... After realizing that splitting the transfer function and the teller function was the right angle to go at, I shamefully 
struggled for a few several minutes trying to figure out how to make my threads have a considerate id number using the code provided but after my on and off research, I then figured the reason my
professor provided the code the way he did was for the intent of seeing actual thread values rather than allowing us the opportunity to shortcut and hard-code a way to increment ids on the same 
thread. After I came to this conclusion I went and looked at my results, verified a consistent deadlock and then I went and commented out the sleep that is in the code to see what happens and to no
surprise, the deadlock was gone and the transfer completed itself; this was when I came to the conclusion that I had completed phase3.c


Phase 4: Deadlock resolution
Uses TimeLock approach to demonstrate the a successful bank transfer between two accounts that NEVER results in a deadlock
Personal Struggles: The urge to do what I did the whole project and use you provided code to build or branch off and try one of the other ideas you recommended given the time gap between both choices.

-Approach: I read phase 4 and knew it would be one of the easier phases but as I was reading the instructions for it I noticed my professor left a challenge for us, we could either use the
lock-ordering method that he provided code with or we could use the other three deadlock resolutions. After some research I came to the conclusion that my best bet for something different but still 
as easy as I initially saw phase 4 to be would be the time lock method. I went into the code and didn't change nothing but two lines... well didn't remove nothing but two lines. The timelock method
replaced two lines with about 14 but I can safely say that the second attempt after adding the general timelock method setup to my code and we were compiling without errors. I did fail on my
first compile because I couldn't figure out why timelocks had a return in its failure case, so like the rest of the code I just put NULL after the return statement and left it at that. After a failed
compilation I then understood why the fail case returned, and it was simply because the program is trying to avoid a deadlock not get another one trying to get hold of a lock. This was when I found 
myself proud to have tried something different than the instructions and also proud that I had completed all phases of this project.
