# Experimental evidence
Original serial logs from Proteus; filenames are preserved. Some Master/Slave names were swapped on export: identify streams by headers, not names.
- PI_Master_Test_Log_Full.txt: slave (ms, SP, PV, duty, edges, fault)
- PI_Slave_Test_Log_Full.txt: master (ms, mode, SP, tx_result, status, PV, duty)
- P_Only_Master_Log.txt and PI_NoLoad_Master_Log.txt: slave streams
- PI_Trial02_Slave.txt: master stream
- Load comparison uses 1% and 50% separate runs; 0% was rejected by the motor model.
- Open-loop points are transcribed from simulation screenshots, not serial-log-derived.
- The final report is available in [Documentation](../Documentation/README.md).
## Reproduce the graphs
Install Python 3 and run from the repository root:
```
python -m pip install numpy matplotlib
python Experimental_Evidence/Python_Analysis/plot_results.py
```
This regenerates the six experimental plots using actual log rows and recorded open-loop data. AI assistance was used for analysis and plotting.

## Evidence folders
- [Raw logs](Raw_Logs/)
- [Performance graphs](Performance_Graphs/)
- [Python analysis](Python_Analysis/)
- [Screenshots](Screenshots/)

[Back to main README](../README.md)
