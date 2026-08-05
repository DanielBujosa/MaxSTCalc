# MaxSTCalc

MaxSTCalc is a research prototype that computes the per-link Scheduled
Traffic (ST) interference constraints used by the EAST approach for
mixed-criticality Time-Sensitive Networking (TSN).

The implementation accompanies the research presented in:

> Daniel Bujosa, Silviu S. Craciunas, and Saad Mubeen,  
> "Efficient AVB-aware Scheduling for Critical Traffic in
> Time-sensitive Networks."

Paper:  
https://ieeexplore.ieee.org/document/11558390

## Overview

Time-Sensitive Networking supports different traffic classes with
different timing requirements. Scheduled Traffic (ST) uses time-aware
transmission schedules, while Audio Video Bridging (AVB) traffic is
typically regulated by the Credit-Based Shaper (CBS).

The placement of ST transmission windows affects the worst-case latency
experienced by AVB traffic. EAST addresses this interaction by first
calculating the maximum amount of ST interference that each AVB stream
can tolerate without missing its deadline.

MaxSTCalc implements this analytical step. It:

1. Reads the ST, AVB, and non-real-time stream configuration.
2. Computes the non-ST interference experienced by AVB streams.
3. Determines the maximum admissible ST interference.
4. Derives per-link sliding-window parameters for the ST scheduler.

For each network link, the program produces three parameters:

- `X`: the link-specific scaling factor corresponding to
  $\gamma_l$ in the paper.
- `A`: the maximum ST transmission time permitted within a sliding
  window, corresponding to $A^l_{STI}$.
- `T`: the sliding-window duration, corresponding to $T^l_{STI}$.

An ST scheduler can use these parameters to ensure that no interval of
duration `T` contains more than `A` units of ST transmission. Satisfying
these constraints ensures that the AVB traffic does not experience more
ST interference than allowed by its timing requirements.

## Scope

This repository contains the Max-ST-interference calculation component
of EAST. It does not include the complete ST scheduling procedure or
the modified HERMES scheduler described in the paper.

The code is provided as a research artifact and illustrative
implementation. It is not intended to be a production-ready networking
tool.

## Repository structure

```text
MaxSTCalc/
|-- Example/
|   |-- MaxSTCalc.exe
|   |-- Test.bat
|   `-- Experiment0/
|       |-- MaxST_Input.txt
|       |-- MaxST.txt
|       `-- MaxSTCalc_time.txt
|-- SourceCode/
|   |-- analysis.c
|   `-- analysis.h
`-- README.md
```

- `SourceCode/analysis.c`: implementation of the analysis.
- `SourceCode/analysis.h`: data structures, traffic classes, constants,
  and global analysis state.
- `Example/MaxSTCalc.exe`: precompiled Windows executable.
- `Example/Test.bat`: script that runs the supplied experiment.
- `Example/Experiment0/MaxST_Input.txt`: example network and traffic
  configuration.
- `Example/Experiment0/MaxST.txt`: per-link parameters produced by the
  analysis.
- `Example/Experiment0/MaxSTCalc_time.txt`: measured analysis time.

## Platform requirements

The current implementation requires Windows because it uses:

- `windows.h`
- `QueryPerformanceCounter`
- Windows-style relative file paths

To compile the program, install Microsoft Visual Studio or the Visual
Studio Build Tools with the **Desktop development with C++** workload.

## Compiling the source code

Open the **Developer Command Prompt for Visual Studio** and navigate to
the `Example` directory:

```bat
cd path\to\MaxSTCalc\Example
```

Compile the source with the Microsoft C compiler:

```bat
cl /O2 ..\SourceCode\analysis.c /Fe:MaxSTCalc.exe
```

This creates `MaxSTCalc.exe` inside the `Example` directory.

The repository already includes a precompiled executable, so compilation
is not required to run the supplied example.

## Running the example

Open a Command Prompt and navigate to the `Example` directory:

```bat
cd path\to\MaxSTCalc\Example
```

Run experiment `0`:

```bat
MaxSTCalc.exe 0
```

Alternatively, run:

```bat
Test.bat
```

The working directory must be `Example` because the program resolves
the experiment directory using the relative path:

```text
.\Experiment0\
```

## Input format

The input file is organized as a sequence of `message` blocks. A
simplified example is:

```text
message
length = 500
period = 30000
deadline = 30000
priority = ClassA
linkNbr = 2
link = 1
link = 2
jitterIn = 0
initOffset = 0
```

The principal fields are:

- `length`: Ethernet frame length in bytes.
- `period`: stream period in microseconds.
- `deadline`: end-to-end deadline in microseconds.
- `priority`: traffic class.
- `linkNbr`: number of links traversed by the stream.
- `link`: identifier of each traversed link.
- `offset`: scheduled offset used for ST streams, when present.

Supported traffic classes are:

- `ST`
- `ClassA`
- `ClassB`
- `ClassC`
- `ClassD`
- `ClassE`
- `ClassF`
- `NRT`

The supplied example uses ST, Class A, Class B, and NRT traffic.

## Analysis flow

The executable performs the following operations:

1. `addMessage_industry()` reads the experiment description.
2. `initialize()` initializes the analysis state.
3. `extractTransTime()` calculates frame transmission times and ST
   utilization.
4. `addIdleSlope_industry()` assigns AVB bandwidth proportionally to
   the traffic load.
5. `cycleLink()` determines the ST cycle on each link.
6. `Compute_max_STI()` calculates non-ST interference and the maximum
   admissible ST interference.
7. `Compute_ST_Reserved_Bandwidth()` derives the per-link scaling
   factors.
8. `Compute_AT()` calculates the `A` and `T` sliding-window parameters.
9. `Print_resoult()` writes the results and execution time.

## Output

The analysis writes its per-link results to:

```text
Example\Experiment0\MaxST.txt
```

Each result has the following form:

```text
link = 1
X = 28.170000
A = 1183864976
T = 3366850451
```

The measured execution time, in seconds, is written to:

```text
Example\Experiment0\MaxSTCalc_time.txt
```

The current implementation opens both output files in append mode.
Running the program multiple times therefore adds new results to the
existing contents.

## Implementation limits

The current source configuration supports:

- Up to 100 network links.
- Up to 30,000 Ethernet messages.
- A default link speed of 100 Mbit/s.
- Windows execution only.

The parser expects the same line-oriented input convention used by the
supplied example.

## Citation

If you use this implementation in academic work, please cite:

```bibtex
@inproceedings{bujosa_east,
  author = {Daniel Bujosa and Silviu S. Craciunas and Saad Mubeen},
  title = {Efficient AVB-aware Scheduling for Critical Traffic in
           Time-sensitive Networks},
  note = {Available through IEEE Xplore, document 11558390}
}
```

## License

No open-source license is currently provided. All rights remain reserved
by the copyright holder.
