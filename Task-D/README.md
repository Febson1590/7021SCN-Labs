# Task D – Dynamic Analysis and Exploit Development

## 1. Overview

This task involved conducting a penetration test on a vulnerable Flask web application using manual and automated testing techniques.

Burp Suite was used to check HTTP requests and responses and to test for SQL injection in the login functionality. OWASP ZAP was then used to perform an automated scan to identify additional security vulnerabilities.

The testing exposed weaknesses in input handling, cookie security and the HTTP security headers. All the findings were captured with screenshots and an HTML report produced by OWASP ZAP.

## 2. Testing Environment and Tools

The web application was tested in a Debian virtual machine to provide an isolated environment for security testing.

| Component              | Details                 |
| ---------------------- | ----------------------- |
| Operating System       | Debian Linux            |
| Application Framework  | Flask (Python)          |
| Database               | SQLite                  |
| Target URL             | `http://127.0.0.1:5000` |
| Manual Testing Tool    | Burp Suite              |
| Automated Testing Tool | OWASP ZAP 2.17.1        |

All tests were conducted against the local application within the virtual machine.

## 3. Manual SQL Injection Testing Using Burp Suite

Burp Suite was used to capture the login request containing the username and password. The request was then sent to Burp Repeater, where both fields were modified separately to examine how the application responded.

### 3.1 Baseline Login Request

An initial login request was sent through Burp Repeater to observe the application's response before testing for SQL injection. This response was used as a reference for comparison during testing.

![Baseline login request and response](screenshots/01-Login-Baseline-Response.png)

_Figure 1: Baseline login request and response captured in Burp Repeater._

### 3.2 SQL Injection Detection

A single quotation mark was added to the username and password fields separately to test for SQL injection. In both cases, the application returned an HTTP 500 Internal Server Error and exposed an SQLite database error.

![SQL injection error detection](screenshots/02-SQL-Injection-Error-Detection.png)

_Figure 2: Database error returned after modifying the login input._

To understand what caused the database error, the login function in `app.py` was examined. Line 140 showed that the username and password were inserted directly into the SQL query without parameterisation. This confirmed the presence of an SQL injection vulnerability.

## 4. Automated Security Testing Using OWASP ZAP

Following the manual testing with Burp Suite, OWASP ZAP was used to scan the web application for additional security vulnerabilities.

The Automated Scan feature in OWASP ZAP was used with the Dev Standard scan policy. The traditional spider was enabled to discover accessible pages and endpoints, which were then tested for security vulnerabilities through active scanning.

The automated scan identified 11 different types of security alerts, categorised by risk level in the table below.

| Risk Level    | Number of Alert Types |
| ------------- | --------------------: |
| High          |                     1 |
| Medium        |                     3 |
| Low           |                     4 |
| Informational |                     3 |
| **Total**     |                **11** |

![OWASP ZAP automated scan results](screenshots/03-ZAP-Automated-Scan-Results.png)

_Figure 3: OWASP ZAP automated scan results showing the identified security alerts._

SQL injection was the only high-risk alert identified by OWASP ZAP, although it was reported with low confidence. Other findings included missing security headers, lack of CSRF tokens and insecure cookie settings.

The full scan results, including risk levels, confidence ratings and recommended security measures, are available in the [OWASP ZAP HTML Report](2026-12-06-ZAP-Report.html).

## 5. Vulnerability Findings and Risk Assessment

The findings from the manual testing and automated scan were reviewed to understand their potential impact on the application's security.

| Vulnerability                          | Risk Level | Potential Impact                                                                        |
| -------------------------------------- | ---------- | --------------------------------------------------------------------------------------- |
| SQL Injection                          | High       | Unauthorised access to or manipulation of database records.                             |
| Absence of Anti-CSRF Tokens            | Medium     | Unauthorised actions may be performed on behalf of authenticated users.                 |
| Content Security Policy Header Not Set | Medium     | Reduced browser protection against script injection attacks.                            |
| Missing Anti-clickjacking Header       | Medium     | Users may be tricked into interacting with the application through a malicious webpage. |
| Cookie No HttpOnly Flag                | Low        | Cookies may be accessed through client-side scripts.                                    |
| Cookie without SameSite Attribute      | Low        | Increased exposure to cross-site request forgery attacks.                               |
| Server Version Information Disclosure  | Low        | Exposed server version information may help identify other weaknesses.                  |
| X-Content-Type-Options Header Missing  | Low        | Browsers may incorrectly interpret the content type of a response.                      |

SQL injection was considered the most serious finding because it could affect authentication and allow unauthorised access to the database. Although OWASP ZAP reported this vulnerability with low confidence, the manual tests exposed database errors. Examination of the login function in `app.py` confirmed that user input was inserted directly into the SQL query without parameterisation.

The three informational alerts were not classified as security vulnerabilities, as they mainly provided information about authentication, cookie handling and session management.

The remaining three alerts were informational: Authentication Request Identified, Cookie Poisoning and Session Management Response Identified. These were not treated as confirmed vulnerabilities because they highlighted areas of interest rather than demonstrating exploitable security flaws.

## 6. Recommended Security Controls

Based on the findings from the manual testing and OWASP ZAP scan, the following security controls are recommended to address the identified weaknesses.

| Vulnerability                         | Recommended Security Control                                                                           |
| ------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| SQL Injection                         | Use parameterised SQL queries instead of inserting user input directly into queries.                   |
| Absence of Anti-CSRF Tokens           | Implement CSRF tokens and validate them when forms are submitted.                                      |
| Missing Content Security Policy       | Configure a `Content-Security-Policy` header to restrict the sources of content loaded by the browser. |
| Missing Anti-clickjacking Header      | Configure the `X-Frame-Options` header or the CSP `frame-ancestors` directive.                         |
| Cookie No HttpOnly Flag               | Enable the `HttpOnly` attribute on sensitive cookies.                                                  |
| Cookie without SameSite Attribute     | Configure the `SameSite` attribute to restrict cross-site cookie transmission.                         |
| Server Version Information Disclosure | Remove unnecessary server version information from HTTP response headers.                              |
| X-Content-Type-Options Header Missing | Set the `X-Content-Type-Options` header to `nosniff`.                                                  |

## 7. Tool Assessment and Limitations

Burp Suite was useful for examining individual HTTP requests and responses. It allowed the login inputs to be modified manually and helped identify database errors that indicated an SQL injection vulnerability. However, manual testing can be time-consuming and depends on the tester's understanding of the application.

OWASP ZAP provided broader coverage by identifying security issues that were not investigated during manual testing, including missing security headers and insecure cookie settings. However, the SQL injection alert was reported with low confidence, showing why automated findings require further investigation.

The automated scan was also performed without a configured authenticated session, which limited the coverage of pages that required authentication.

Although both tools were useful in identifying security weaknesses, neither provided complete coverage of the application. Combining manual and automated testing helped identify vulnerabilities and better understand their potential impact.
