# Simulation of Inextensible Hair and Fur

Final research project for COMP4610/8610 (Advanced Computer Graphics), Semester 6 2024,
Australian National University.

**Team (Group 88):** Shiqi Ding (u7516709), Kevin Zhu (u7338066), Yu Sun (u7543503)

## Overview

This project explores real-time simulation of inextensible hair and fur, starting from
the classic Follow-The-Leader (FTL) and Position-Based Dynamics (PBD) methods and
extending them with three improved approaches: Implicit Position-Based Dynamics (IPBD),
a Reformed Strain-Based Dynamics method (RSBD/SBD), and Extended Position-Based
Dynamics (XPBD). Across our experiments, XPBD gave the best balance of stability,
computational efficiency, and visual realism.

See [`final_report.pdf`](./final_report.pdf) for the full write-up, including related
work, algorithm pseudocode, and experimental comparison of the methods.

## Contents

- [`FurSimulationCode/`](./FurSimulationCode) — our C++ implementation of FTL, PBD,
  IPBD, SBD, and XPBD hair simulation algorithms.
- [`final_report.pdf`](./final_report.pdf) — the final project report.

## Acknowledgements

`FurSimulationCode/` builds on the open-source
[FurSimulation](https://github.com/derselbst/FurSimulation) framework (Tom Moebert /
Mathias Putz) as a starting scaffold (rendering/visualisation harness, project
structure), on top of which we implemented and compared the FTL, PBD, IPBD, SBD, and
XPBD simulation methods described in the report.

## Build

See [`FurSimulationCode/README.md`](./FurSimulationCode/README.md) for dependency
installation (OpenGL, GLM, GLUT, Boost) and run instructions.
