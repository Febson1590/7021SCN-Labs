# Task A — Vulnerability Discovery and Remediation

## 1. Vulnerability Identification

The C program `vulnerable-code.c` has a stack-based buffer overflow vulnerability (CWE-121) in the `checkAccess()` function.
The function uses `gets()` to read user input into an 8-byte buffer, but it does not check how much data is entered. This buffer can only safely store seven characters plus the null terminator.
Entering more than seven characters can overwrite nearby memory and change the value of `isAdmin`. This could allow someone to gain administrative access without proper authorisation.

## 2. Vulnerability Analysis and Exploitation

The vulnerable program was compiled using GCC with the GNU99 standard, stack protection disabled and an executable stack enabled.
The program was first run with normal input to establish its expected behaviour and this gave standard user access. When oversized input was entered, it exceeded the buffer capacity and corrupted nearby memory. This altered the value of `isAdmin` and resulted in admin access being granted without authorisation (see Figure 1).

![Buffer overflow before remediation](screenshots/01-Buffer-Overflow-Before-Remediation.png)

_Figure 1: Unauthorised administrative access resulting from a buffer overflow._

The program was compiled and run with AddressSanitizer (ASan) to further investigate the vulnerability. The diagnostic report found a stack-based buffer overflow in the `buffer` variable declared at line 5. Figure 2 shows that an invalid memory read happened during the `printf()` operation at line 11, which made AddressSanitizer stop the program.

![AddressSanitizer detection](screenshots/02-AddressSanitizer-Detection.png)

_Figure 2: Stack-based buffer overflow detected by AddressSanitizer._

These results show how an uncontrolled input operation can corrupt memory and in turn interfere with access control decisions in the program.

## 3. Vulnerability Remediation

The vulnerability was resolved in `vulnerable-code-fixed.c` by using `fgets()` instead of `gets()`, which helps make sure input does not go beyond the buffer size.
The `sizeof` operator is used to determine the buffer size, allowing `fgets()` to read a maximum of seven characters and store a null terminator. Input failure is handled safely, and `strcspn()` removes the trailing newline.
The corrected program was compiled using GCC with optimisation (`-O2`) and stack protection (`-fstack-protector-strong`) enabled.
These changes prevent the identified buffer overflow and provide additional protection against stack corruption. If someone enters more than seven characters, the input is simply shortened instead of being rejected.

## 4. Verification of Remediation

The corrected program was tested using the same inputs as the vulnerable version. When given normal input, it returned the expected greeting. Oversized input was limited to seven characters for safety. In both cases, standard user access stayed the same, as shown in Figure 3.

![Buffer overflow after remediation](screenshots/03-Buffer-Overflow-After-Remediation.png)

_Figure 3: Corrected program maintaining standard user access._

AddressSanitizer was run again on the corrected program to check for any memory errors. As shown in Figure 4, the program was able to handle the oversized input with no memory errors reported.

![AddressSanitizer after remediation](screenshots/04-AddressSanitizer-After-Remediation.png)

_Figure 4: AddressSanitizer test showing no memory errors after remediation._

Checksec was run on both the vulnerable and the fixed versions of the program to compare the security features. As Figure 5 shows, the fixed version had both stack canary and NX enabled, whereas PIE and Partial RELRO were the same as in the vulnerable version.

![Checksec security comparison](screenshots/05-Checksec-Security-Comparison.png)

_Figure 5: Comparison of security protections before and after remediation._

The results show that the buffer overflow issue was fixed for the inputs we tested. The extra compiler protections add another layer of security, but they do not take the place of secure coding practices.
