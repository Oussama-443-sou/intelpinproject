# Intel PIN Detection Tool

This project is a Linux binary designed to **detect the presence of Intel PIN** (or similar dynamic binary instrumentation frameworks) by sequentially executing a range of **evasion techniques** described in the paper:

📄 *"Evasion and Countermeasures Techniques to Detect Dynamic Binary Instrumentation Frameworks" (RootedCON 2022)*

The tool implements both:
- the **9 well-known techniques** with publicly available Proof-of-Concepts (PoCs)
- and several **additional techniques** described in the paper, implemented from scratch.

---

## ✅ Features

The binary runs checks for the following detection techniques:

- ✔️ Code Cache Fingerprints  
- ✔️ Instruction Pointer in Unexpected Memory Regions  
- ✔️ Self-Modifying Code  
- ✔️ Memory Region Permission Mismatches  
- ✔️ Process Hierarchy  
- ✔️ Incorrect Emulation of Instructions  
- ✔️ System Library Hooks  
- ✔️ Excessive Full Access Memory Pages  
- ✔️ Performance Degradation  
- ✔️ Timing Discrepancies on Threads  
- ✔️ TLS Access Delay  
- ✔️ Shared Library Injection  
- ✔️ Environment Variable Scan  
- ✔️ Abnormally High Thread Count  

Each technique returns either `Detected` or `Not Detected` in the program output.

---

## 🛠️ Build Instructions

### Dependencies

- `gcc`, `make`, `pthread`
- Intel PIN (place it under `~/intel_pin` or adapt the path)

### Compile the detector

```bash
make
