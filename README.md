### Why Telnet?

Background: Termianl in the old days

- Before PCs with their own OS became common, users worked with terminals (like VT100, Teletype machines)
- These terminals were not computers. They didn't run programs, store file, or process data - they were just input/output devices:
    - Keyboard -> sends character to a computer.
    - Screen/Paper printer -> shows characters coming back.

The real work was done on a host computer (mainframe, minicomputer, etc).

Where Telnet comes in?

- Telnet protocol was created to let a terminal connect to a host over a network.
- But even on the same machine, the Telnet program could be used to simulate a termial session.

Telnet is not really used nowadays for serious work because:

- It sends everything (including passwords) in plain text -> insecure.
- It's been replaced by SSH (Secure Shell) for remote login.
- Modern systems and networking discourage Telnet except for testing/debugging.

FUN: To view Star Wars Episode IV in text form using telnet, open a command prompt or terminal and enter "telnet towel.blinkenlights.nl"
