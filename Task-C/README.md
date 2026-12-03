# Task C — Automated Security Testing

## 1. Task Overview

Automated security testing was integrated into the web application using GitHub Actions and Semgrep. The pipeline performs Static Application Security Testing (SAST) on every push or pull request sent to the main or master branch. The goal is to find vulnerabilities in the application, fix real security issues, review false positives and run further scans to ensure that the fixes are effective.

## 2. Tools and Pipeline Configuration

Semgrep and GitHub Actions were used to automate security testing.

**Semgrep:** It scans the source code for potential security vulnerabilities, without executing the application.

**GitHub Actions:** A CI/CD automation platform that automatically triggers security scans when code changes are pushed or pull requests are made to the main/master branch.

The pipeline is configured in [semgrep-sast.yml](../.github/workflows/semgrep-sast.yml) and uses the OWASP Top Ten ruleset to identify potential security vulnerabilities in the source code.

The `--error` flag was added to cause the pipeline to fail if any security findings were reported.

![Semgrep workflow configuration](screenshots/semgrep-workflow.png)

_Figure 1: Initial Semgrep workflow configuration._

## 3. Initial Security Scan

The initial automated scan identified 47 security findings in 7 files and used 176 security rules. The pipeline failed due to security findings being detected.

One of the vulnerabilities detected was SQL injection. This was due to the user input being directly inserted into the SQL query. Reported results were examined to filter out real security problems from false positives before changes in the source code were made.

![Initial failed security scan](screenshots/Semgrep_Initial_Failed_Scan.png)

_Figure 2: Initial Semgrep scan reporting 47 findings._

## 4. Security Fixes

### SQL Injection

The initial scan found SQL injection vulnerabilities because f-strings were used to insert user input directly into SQL queries. This could allow an attacker to manipulate database queries, bypass authentication or gain access to unauthorised data.

![SQL injection finding](screenshots/SQL_Injection_Before_Fix.png)

_Figure 3: SQL injection vulnerability identified by Semgrep._

**Before the fix — `login()` function:**

```python
query = f"SELECT * FROM users WHERE username = '{username}' AND password = '{password}'"
user = conn.execute(query).fetchone()
```

**After the fix:**

```python
query = "SELECT * FROM users WHERE username = ? AND password = ?"
user = conn.execute(query, (username, password)).fetchone()
```

The vulnerable SQL queries were replaced with parameterised queries. The `?` placeholders ensure that user input is passed separately from the SQL instructions, preventing it from altering the query structure. The same approach was applied to other vulnerable queries across the application.

After implementing these fixes, another automated scan was performed. The number of findings decreased from 47 to 39, showing that eight reported SQL injection findings were resolved.

![Scan after SQL injection fixes](screenshots/SAST-Scan-After-SQL-Injection-Remediation.png)

_Figure 4: Scan results after fixing SQL injection vulnerabilities._

### Cross-Site Scripting (XSS)

Semgrep identified potential XSS vulnerabilities where user-controlled values were displayed directly in HTML. For example, customer reviews were rendered without escaping their content, allowing malicious scripts to potentially execute in another user's browser.

**Before the fix:**

```python
html += f"<p><strong>{review['author_name']}:</strong> {review['comment']}</p>"
```

**After the fix:**

```python
html += f"<p><strong>{escape(review['author_name'])}:</strong> {escape(review['comment'])}</p>"
```

MarkupSafe's `escape()` function was used to ensure that user-controlled values are treated as text rather than executable HTML. However, Semgrep continued to flag some of the escaped HTML expressions, which required further review.

### Insecure Configuration

Two security issues were identified in the application and pipeline configuration:

- **Flask debug mode:** Debug mode was enabled (`debug=True`) which could have exposed some sensitive app information. This was fixed by setting `debug=False`.
- **GitHub Actions checkout:** The checkout action used a version tag (`actions/checkout@v4`). This was replaced with a specific commit hash to reduce the risk of unexpected or unauthorised changes to the pipeline.

## 5. Security Findings Triage

The Semgrep findings were reviewed against the source code to distinguish genuine security issues from false positives.

| Finding                     | Classification | Action Taken                                                  |
| --------------------------- | -------------- | ------------------------------------------------------------- |
| SQL injection               | True positive  | Replaced vulnerable SQL queries with parameterised queries.   |
| Unescaped HTML content      | True positive  | Escaped user-controlled values using MarkupSafe.              |
| Flask debug mode            | True positive  | Disabled debug mode.                                          |
| Unpinned checkout action    | True positive  | Pinned the action to a specific commit hash.                  |
| Nine remaining XSS findings | False positive | Reviewed the affected code and applied targeted suppressions. |

### False Positive Handling

After the security fixes, Semgrep continued to flag nine XSS findings. These were reviewed against the affected code before being classified as false positives.

| Affected Function | Findings | Justification                                         |
| ----------------- | -------: | ----------------------------------------------------- |
| `home()`          |        1 | Usernames and product details were escaped.           |
| `edit_product()`  |        2 | Dynamic product values were escaped before rendering. |
| `product_page()`  |        3 | Product details and customer reviews were escaped.    |
| `admin_panel()`   |        3 | Usernames and product names were escaped.             |
| **Total**         |    **9** |                                                       |

The findings were suppressed using `nosemgrep` comments specifying the relevant rule IDs, alongside comments explaining why each suppression was justified.

Only the affected rules were suppressed at specific locations, rather than disabling them across the application. These suppressions should be reviewed if the affected code changes, as future modifications could introduce genuine vulnerabilities.

![False positive suppression](screenshots/SAST-False-Positive-Suppression.png)

_Figure 5: False positive suppression._

## 6. Final Scan Results

After fixing the identified security issues and reviewing the false positives, the automated security scan was run again.

The final scan reported zero findings, and the GitHub Actions workflow completed successfully.

![Final successful scan](screenshots/SAST-Final-Successful-Scan.png)

_Figure 6: Final Semgrep scan reporting zero findings._

The workflow history shows the progress from the initial failed scan to the final successful scan, demonstrating the improvements made to the application and pipeline configuration.

![Security scan progression](screenshots/SAST-Workflow-Progression.png)

_Figure 7: Progression from failed to successful security scans._

Although the final scan reported zero findings, this does not mean the application is free from vulnerabilities. Semgrep's detection is limited to the configured ruleset, and some security issues may require dynamic testing or manual code review.
