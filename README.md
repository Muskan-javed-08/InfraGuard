# InfraGuard

### Smart Infrastructure Safety Monitoring System

InfraGuard is an infrastructure monitoring and safety assessment project designed to help identify damage, analyze risks, prioritize inspections, and support maintenance decisions for bridges and roads.

## Problem Statement

Infrastructure damage can create serious safety risks when it is not identified, monitored, or maintained on time. InfraGuard aims to provide a structured way to register infrastructure, record damage, assess risk, and prioritize inspections.

## Our Solution

InfraGuard includes a C++ program and an HTML-based web interface to support infrastructure monitoring, damage assessment, risk analysis, and maintenance decisions. The C++ program and HTML interface are included as separate components; this repository does not claim that they are connected to each other.

## Key Features

1. **Register New Infrastructure (Bridge/Road)** – Register and manage infrastructure details.
2. **Report Infrastructure Damage** – Record damage and its condition.
3. **Calculate Inspection Priority** – Calculate which infrastructure requires inspection first.
4. **View All Infrastructure** – Display registered bridges and roads.
5. **View Inspection History** – Review previous inspection records.
6. **Compare Latest Damage Reports** – Compare recent damage reports.
7. **Rank All Infrastructure by Priority** – Arrange infrastructure according to inspection priority.
8. **Generate Maintenance Recommendation** – Provide maintenance suggestions based on assessed conditions.
9. **Project Dashboard** – Display an overview of infrastructure information and monitoring activities.
10. **Smart Risk Analysis** – Analyze infrastructure conditions and identify risk levels.
11. **Automatic Alert Center** – Display alerts for infrastructure requiring attention.
12. **Generate Professional Inspection Report** – Generate structured inspection reports.

## Technologies Used

| Technology | Purpose |
|---|---|
| **HTML** | Defines the web interface structure. |
| **CSS** | Controls design, colours, layout and responsiveness. |
| **JavaScript** | Handles interface navigation and the web prototype's interactive functions. |
| **C++** | Implements the core logic of the separate console program. |

## Project Structure

```text
InfraGuard/
├── frontend/
│   ├── app.html
│   └── website.html              
├── src/
│   └── main.cpp
    |__bridges.txt
    |__InfraGuard_Inspection_Report.txt
    |__reports.txt
├── screenshots/
│   ├── dashboard.png            
│   └── prototype.png             
├── README.md
└── LICENSE
```

## How to Run

### Website / App Prototype

1. Open the `frontend` folder.
2. Open `app.html` in a web browser.
3. Explore the available prototype features.

### C++ Program

1. Open the `src` folder in a C++ IDE.
2. Compile `main.cpp` using a C++ compiler that supports C++11 or later.
3. Run the program with the `src` folder as its working directory. It creates `bridges.txt`, `reports.txt`, and `InfraGuard_Inspection_Report.txt` in the working directory when the relevant functions are used.

## Screenshots

Add actual screenshots of the website dashboard and app prototype to the `screenshots` folder. Use the filenames shown in the project structure, or update this README to match your filenames.

## Team Members & Contributions

### Team Member 1 – Muskan Javed

- Developed the first six modules of the project.
- Designed and developed the InfraGuard app prototype.
- Tested the combined project and reviewed the website.

### Team Member 2 – Barina Qamar

- Developed the remaining six modules (Modules 7–12).
- Designed and developed the InfraGuard website.
- Tested the combined project and reviewed the app prototype.

### Collaborative Work

- Both team members jointly developed and agreed on the InfraGuard project idea.
- Project planning, problem identification, and feature ideas were discussed and decided together.
- Development work was divided between both members, with each responsible for six modules.
- Both members contributed to combining their independently developed modules into one complete project.
- Each member cross-tested and reviewed the other member's work.
- Both collaborated on final integration, testing, and project improvements.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.
