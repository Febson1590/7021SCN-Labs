# Task E – Compliance and Supply Chain

## 1. Overview

This task is focused on Software Supply Chain Security and Compliance by generating a Software Bill of Materials (SBOM) for a containerised Flask web application.

The application was containerised with Docker and a GitHub Actions pipeline was created to automatically generate a CycloneDX SBOM using Anchore Syft. The pipeline was further extended to perform vulnerability scanning using Aqua Trivy and to impose a security gate to fail the workflow on detection of critical vulnerabilities.

## 2. Application Containerisation

The Flask web application was containerised using Docker within GitHub Codespaces. A Dockerfile was created to define a consistent application environment using the `python:3.9-slim` base image.

The following configurations were implemented:

- A lightweight base image to reduce unnecessary components.
- A `requirements.txt` file to define the application dependencies.
- A non-root user (`secureuser`) to reduce the risks associated with running applications with elevated privileges.
- A `.dockerignore` file to exclude unnecessary files and directories from the build context.
- Port 8080 for accessing the containerised application.

The Docker image was successfully built and the application was tested to confirm that it operated correctly within the container.

[View Dockerfile](../Dockerfile) | [View requirements.txt](../requirements.txt) | [View .dockerignore](../.dockerignore)

## 3. Container Image Publication

The Docker image was tagged and published to GitHub Container Registry (GHCR) as a private container package.

The published image was:

`ghcr.io/febson1590/my-flask-app:v1`

The registry provides centralised image storage and version management, while the SHA-256 image digest enables identification of a specific published image.

The successful image push and package publication were verified through the terminal output and GitHub Packages.

**Evidence:**

- [Figure 1 – Container Image Push to GHCR](screenshots/01-GHCR-Image-Push.png)
- [Figure 2 – Published Container Package](screenshots/02-GHCR-Published-Package.png)

## 4. Automated SBOM Generation

A GitHub Actions workflow (`generate-sbom.yml`) was created to automate SBOM generation whenever changes are pushed to the main or master branch.

The workflow builds a local Docker image named `temp-target:latest` and uses Anchore Syft to identify the software components installed within it. The results are generated in CycloneDX JSON format and uploaded as a downloadable artefact named `cyclonedx-sbom`.

Scanning the built container rather than just the `requirements.txt` file allows the SBOM to capture both Python dependencies and operating system packages inherited from the base image.

Automating this process removes the need to generate the SBOM manually after every code change.

The initial SBOM workflow completed successfully, confirming that the container could be built and the SBOM generated and uploaded automatically.

[View GitHub Actions Workflow](../.github/workflows/generate-sbom.yml)

**Evidence:**

- [Figure 3 – Successful SBOM Generation Pipeline](screenshots/03-SBOM-Pipeline-Success.png)

## 5. SBOM Results and Verification

The generated `sbom.json` file was downloaded from GitHub Actions and inspected to confirm its contents.

The following information was recorded:

| Item | Details |
| --- | --- |
| SBOM format | CycloneDX JSON |
| Specification version | 1.6 |
| Generation tool | Anchore Syft 1.42.3 |
| Container image | temp-target |
| Generation date | 3 December 2026 |

The SBOM contains component names, installed versions, dependency information and unique identifiers. It also records the container's SHA-256 identifier, allowing the inventory to be associated with the scanned container.

Although the SBOM provides a detailed inventory of software components, it does not establish whether those components are secure. This required a separate vulnerability scan.

**Evidence:**

- [Figure 8 – Generated SBOM Contents](screenshots/08-SBOM-Contents.png)
- [View Generated SBOM](sbom.json)

## 6. Automated Vulnerability Scanning

The workflow was extended to include Aqua Trivy, which scans the generated SBOM for known vulnerabilities. A separate job was created to download the SBOM, perform the scan and upload the results as `trivy-report.txt`.

The scan identified 118 vulnerability findings across the container's operating system and Python packages.

| Severity | Debian Packages | Python Packages | Total |
| --- | ---: | ---: | ---: |
| Unknown | 2 | 0 | 2 |
| Low | 45 | 3 | 48 |
| Medium | 37 | 7 | 44 |
| High | 22 | 1 | 23 |
| Critical | 1 | 0 | 1 |
| **Total** | **107** | **11** | **118** |

Approximately 91% of the findings came from operating system packages. This demonstrates why scanning only the application's Python dependencies would have provided an incomplete view of its security risks.

The workflow was initially configured to report vulnerabilities without failing the pipeline. This allowed the findings to be reviewed before introducing a security gate.

**Evidence:**

- [Figure 4 – Successful SBOM and Trivy Pipeline](screenshots/04-SBOM-and-Trivy-Pipeline-Success.png)
- [Figure 5 – Trivy Vulnerability Scan Results](screenshots/05-Trivy-Vulnerability-Scan.png)
- [View Vulnerability Report](trivy-report.txt)

## 7. Critical Vulnerability Security Gate

After reviewing the vulnerability scan results, a security gate was added to the workflow. Trivy was configured with a `CRITICAL` severity filter and an exit code of `1` to fail the workflow whenever a critical vulnerability was detected.

During the subsequent run, Trivy identified one critical vulnerability in the OpenSSL package. The SBOM generation completed successfully, but the vulnerability scanning job failed as intended.

The vulnerability report was uploaded before the security gate executed, ensuring that the findings remained available for investigation even when the workflow failed.

This demonstrates that the pipeline can enforce a defined security threshold rather than simply report vulnerabilities. However, the gate does not resolve the detected vulnerabilities, and findings still require investigation and remediation.

**Evidence:**

- [Figure 6 – Critical Vulnerability Security Gate](screenshots/06-Trivy-Critical-Vulnerability-Gate.png)
- [Figure 7 – Workflow Progression](screenshots/07-SBOM-Workflow-Progression.png)

## 8. NIST SSDF Compliance

The implementation supports several practices within the NIST Secure Software Development Framework (SP 800-218, Version 1.1).

| SSDF Task | Implementation |
| --- | --- |
| PS.3.2 | The generated SBOM records software components and their versions, supporting component traceability. |
| PW.4.4 | Trivy checks third-party components for known vulnerabilities. |
| PO.4.1 | The security gate defines a measurable security criterion by rejecting workflow runs containing critical vulnerabilities. |
| PO.4.2 | The SBOM and vulnerability report are retained as evidence for security reviews and audits. |
| RV.1.1 | Automated vulnerability scanning supports the identification of known vulnerabilities as the software evolves. |

The SBOM also provides a useful reference when new vulnerabilities are disclosed, allowing developers to identify whether affected components are present in the application.

However, generating an SBOM and enforcing a security gate do not guarantee full compliance. Identified vulnerabilities must still be assessed, addressed and monitored throughout the software lifecycle.

[View Detailed SSDF Mapping](ssdf-mapping.md)


