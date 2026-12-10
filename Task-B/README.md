# Task B – Threat Modelling

## 1. System Overview

Febson Academy is a hypothetical web application for a secondary school. Students can view their grades and attendance, teachers can record and update academic records for their assigned classes, and administrators can manage user accounts and roles.

Because the application processes personal information, login credentials, and academic records, security measures are essential to prevent unauthorised access, data disclosure, and modification of sensitive information.

OWASP Threat Dragon is used to create the data flow diagrams and document the security threats. These threats are identified using STRIDE methodology and security requirements are proposed to mitigate them.

## 2. System Scope and Functionality

The application supports three user roles with different access permissions.

| Actor         | Functionality                                                                |
| ------------- | ---------------------------------------------------------------------------- |
| Student       | Log in, log out and view their own grades and attendance.                    |
| Teacher       | Log in, log out, view and update grades and attendance for assigned classes. |
| Administrator | Log in, log out, create and update user accounts and manage user roles.      |

The system consists of four main processes:

- Authentication
- User Management
- Academic Records Management
- Audit Logging

Access permissions must be enforced on the server. Students can only view their own academic records, teachers can only view and update records for their assigned classes, and administrators cannot modify grades or attendance.

## 3. Data Flow Diagrams (DFDs)

The application is modelled using three levels of data flow diagrams to identify system components, data flows and trust boundaries.

### 3.1 Level 0 – Context Diagram

![Level 0 Context Diagram](diagrams/Level-0-Context-DFD.png)

_Figure 1: Febson Academy Level 0 Context Diagram._

The context diagram shows the interaction between students, teachers, administrators and the web application.

The Application Trust Boundary (TB1) is the boundary between the web application and students, teachers and administrators. Across this boundary login credentials, session information, and academic records are exchanged.

### 3.2 Level 1 – Data Flow Diagram

![Level 1 Data Flow Diagram](diagrams/Level-1-DFD.png)

_Figure 2: Febson Academy Level 1 Data Flow Diagram._

The Level 1 DFD breaks down the web application into four processes: Authentication, User Management, Academic Records Management and Audit Logging. It also shows the interaction of these processes with the session records, user records, academic records and audit logs.

Two trust boundaries are identified:

- **TB1 – Application Trust Boundary:** Separates external users from the application processes.
- **TB2 – Data Layer Trust Boundary:** Separates application processes from the data stores.

These boundaries identify where user requests and sensitive data pass between different trust zones, providing a basis for the STRIDE threat analysis.

### 3.3 Level 2 – Authentication DFD

![Level 2 Authentication DFD](diagrams/Level-2-Authentication-DFD.png)

_Figure 3: Febson Academy Level 2 Authentication DFD._

The Level 2 DFD breaks down the Authentication process into three subprocesses:

- **1.1 Credential Verification:** Verifies user credentials against stored account details.
- **1.2 Session Management:** Creates and validates user sessions and retrieves user roles.
- **1.3 Logout:** Invalidates user sessions when users log out.

Authentication was selected for further analysis because it controls access to the application for all three user roles. The diagram also shows how authentication interacts with User Management, Academic Records Management and Audit Logging.

## 4. STRIDE Threat Analysis

The STRIDE methodology was applied to the processes, data stores and data flows within Febson Academy. A total of 20 potential security threats were identified and documented in OWASP Threat Dragon.

| STRIDE Category        | Security Property Affected | Number of Threats |
| ---------------------- | -------------------------- | ----------------: |
| Spoofing               | Authentication             |                 3 |
| Tampering              | Integrity                  |                 6 |
| Repudiation            | Non-repudiation            |                 1 |
| Information Disclosure | Confidentiality            |                 6 |
| Denial of Service      | Availability               |                 2 |
| Elevation of Privilege | Authorisation              |                 2 |
| **Total**              |                            |            **20** |

### 4.1 Spoofing

Three spoofing threats were identified within the authentication process.

| Threat ID | Threat                       | Affected Component      | Severity |
| --------- | ---------------------------- | ----------------------- | -------- |
| 1         | Unauthorised Account Access  | Credential Verification | High     |
| 3         | Session Hijacking            | Session Management      | High     |
| 5         | Improper Session Termination | Logout                  | High     |

An attacker could gain unauthorised access to a user's account by using stolen login credentials, a stolen session token or a session that has not been properly terminated after logout.

The impact depends on the role of the compromised account. An attacker with access to a student account could view the student's grades and attendance. Access to a teacher account could allow unauthorised changes to academic records, while access to an administrator account could allow unauthorised changes to user accounts and roles.

All three threats are classified as High severity due to their potential impact on account security and the protection of academic records.

### 4.2 Tampering

Six tampering threats were identified across the application processes and data stores.

| Threat ID | Threat                                               | Affected Component          | Severity |
| --------- | ---------------------------------------------------- | --------------------------- | -------- |
| 7         | Tampering with User Roles                            | User Records                | High     |
| 9         | Unauthorised Changes to Academic Records             | Academic Records Management | High     |
| 11        | Unauthorised Account Changes                         | User Management             | High     |
| 14        | Tampering with Audit Logs                            | Audit Logs                  | High     |
| 17        | Unauthorised Modification of Stored Academic Records | Academic Records            | High     |
| 18        | Cross-Site Request Forgery (CSRF)                    | Academic Records Management | High     |

Unauthorised changes to grades and attendance may lead to inaccurate student records. Changes to user roles may allow students or teachers access to functions they aren’t entitled to use. Unauthorised changes to user accounts may prevent legitimate users from accessing the application. If audit logs are tampered with or removed, it may be impossible to determine who made these changes and when.

All six threats are classified as High severity because they could compromise the integrity of academic records, user accounts and audit logs.

### 4.3 Repudiation

One repudiation threat was identified within the audit logging process.

| Threat ID | Threat                | Affected Component | Severity |
| --------- | --------------------- | ------------------ | -------- |
| 8         | Missing Audit Records | Audit Logging      | Medium   |

Without proper audit records, teachers and administrators could deny they changed academic records or user accounts. It would be difficult for the school to investigate disputes and determine who made the changes.

This threat is classified as Medium severity because missing audit records make it difficult to investigate unauthorised activities but do not directly compromise access controls.

### 4.4 Information Disclosure

Six information disclosure threats were identified across the application processes, data stores and data flows.

| Threat ID | Threat                                 | Affected Component                | Severity |
| --------- | -------------------------------------- | --------------------------------- | -------- |
| 10        | Unauthorised Access to Student Records | Academic Records Management       | High     |
| 12        | Exposure of Session Records            | Session Records                   | High     |
| 13        | Exposure of Stored Passwords           | User Records                      | High     |
| 15        | Exposure of Login Credentials          | Credential Verification           | High     |
| 19        | Exposure of Data in Transit            | Account Request / Account Details | High     |
| 23        | Exposure of Stored Academic Records    | Academic Records                  | High     |

Weak access controls could allow students to view other students' records or teachers to access records outside their assigned classes. Inadequate protection of passwords, session tokens and data in transit could also expose sensitive information to unauthorised users.

All six threats are classified as High severity because they could compromise the confidentiality of user credentials, personal information and academic records.

### 4.5 Denial of Service

Two threats affecting the availability of Febson Academy were identified.

| Threat ID | Threat                          | Affected Component      | Severity |
| --------- | ------------------------------- | ----------------------- | -------- |
| 2         | Excessive Login Requests        | Credential Verification | Medium   |
| 22        | Academic Records Unavailability | Academic Records        | Medium   |

Excessive login requests could prevent users from accessing the application. High volumes of database requests could also prevent students from viewing their records and teachers from updating grades and attendance.

Both threats are classified as Medium severity based on the expected temporary disruption to school operations.

### 4.6 Elevation of Privilege

Two threats relating to unauthorised access and privileges were identified within the authentication process.

| Threat ID | Threat                                   | Affected Component      | Severity |
| --------- | ---------------------------------------- | ----------------------- | -------- |
| 4         | Unauthorised Access to Higher Privileges | Session Management      | High     |
| 16        | SQL Injection in Login                   | Credential Verification | High     |

Weak permission checks could allow students to access functions restricted to teachers or administrators. SQL injection in the login process could also allow an attacker to bypass authentication and gain unauthorised access to the application.

Both threats are classified as High severity because they could compromise access controls and expose sensitive information or restricted functions.

## 5. Security Requirements

The following security requirements address the threats identified in the STRIDE analysis and define the security controls for the design and development of Febson Academy.

| ID    | Security Requirement                                                                                                                                                                              | Related Threats   |
| ----- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ----------------- |
| SR-01 | Enforce strong password requirements and multi-factor authentication.                                                                                                                             | 1                 |
| SR-02 | Apply rate limiting to login requests and monitor unusual request volumes.                                                                                                                        | 1, 2              |
| SR-03 | Use secure session cookies with Secure, HttpOnly and SameSite attributes, and enforce session expiration.                                                                                         | 3, 18             |
| SR-04 | Invalidate sessions on the server and remove session cookies when users log out.                                                                                                                  | 5                 |
| SR-05 | Enforce role-based access control and verify user permissions on the server before processing requests.                                                                                           | 4, 7, 11          |
| SR-06 | Restrict students to their own academic records and teachers to records for their assigned classes.                                                                                               | 9, 10             |
| SR-07 | Restrict user account and role management to authorised administrators.                                                                                                                           | 7, 11             |
| SR-08 | Record login attempts, logout events, account changes and academic record updates. Include the user ID where available, action, date and time. Passwords and session tokens must not be recorded. | 7, 8, 9, 11       |
| SR-09 | Restrict access to audit logs and prevent unauthorised modification or deletion of log entries.                                                                                                   | 14                |
| SR-10 | Hash passwords using bcrypt with a unique salt for each password and restrict access to stored user records.                                                                                      | 13                |
| SR-11 | Restrict access to stored session records and protect session tokens using cryptographic hashing.                                                                                                 | 12                |
| SR-12 | Use HTTPS for communication between users and the application, and TLS for network communication between the application and the database.                                                        | 3, 15, 19         |
| SR-13 | Use parameterised database queries and validate user inputs on the server.                                                                                                                        | 16                |
| SR-14 | Apply the principle of least privilege to database access and maintain regular backups of academic records and audit logs.                                                                        | 7, 14, 17, 19, 23 |
| SR-15 | Use CSRF tokens to protect requests that modify academic records.                                                                                                                                 | 18                |
| SR-16 | Limit database connections, apply rate limiting to academic record requests and monitor database resource usage.                                                                                  | 22                |
| SR-17 | Encrypt stored academic records and monitor unauthorised access attempts.                                                                                                                         | 23                |

These requirements define the security controls for Febson Academy and provide a basis for security testing during development.

## 6. Threat Prioritisation

| Severity  | Number of Threats |
| --------- | ----------------: |
| High      |                17 |
| Medium    |                 3 |
| Low       |                 0 |
| **Total** |            **20** |

Authentication and access control are the main security priorities, followed by the protection of academic records, user credentials and session data. All identified threats remain open until the proposed security controls have been implemented and tested.

## 7. SDLC Integration

The table below outlines how the security requirements for Febson Academy will be addressed at each stage of the software development lifecycle (SDLC).

| SDLC Phase     | Security Activities                                                                                                               |
| -------------- | --------------------------------------------------------------------------------------------------------------------------------- |
| Requirements   | Define security requirements for authentication, access control, data protection and audit logging.                               |
| Design         | Use the threat model and trust boundaries to guide the design of authentication, session management and database access.          |
| Implementation | Implement password hashing, parameterised queries, server-side permission checks and secure session management.                   |
| Testing        | Verify access permissions, session termination, input validation and protection against unauthorised changes to academic records. |
| Deployment     | Configure HTTPS, secure cookies, database permissions and backup procedures.                                                      |
| Maintenance    | Monitor login activity, review audit logs and update the threat model when application changes introduce new security risks.      |

The complete threat analysis, including threat descriptions and proposed mitigations, is available in the [Threat Model Report (PDF)](febson-academy-threat-model.pdf) and the [OWASP Threat Dragon Model (JSON)](febson-academy-threat-model.json).
