# Smart Irrigation on QNX

A software-in-the-loop smart irrigation project for SCSE 3143 Ubiquitous Computing. A simulated moisture sensor drives pump control on QNX. The experiment compares baseline scheduling with a mutex-protected snapshot and priority inheritance under the same workload.

## Build and run

1. On the Ubuntu build host, source the QNX SDP 8.0 environment with `source ~/qnx800/qnxsdp-env.sh`. Run `make` from the repository root to build the three x86_64 QNX executables.
2. Start a one-vCPU QNX OS 8.0 development target. QEMU with software emulation was used for the recorded tests. Confirm the target with `uname -a` and `pidin info`.
3. Copy the three files from `bin/` and `run_demo.sh` into a writable directory on the QNX target. Use a separate fresh directory for each run so that earlier logs stay intact.
4. On Ubuntu, run `python3 host/dashboard.py --log dashboard.jsonl`.
5. On the QNX target, run `sh run_demo.sh baseline HOST_IP` or `sh run_demo.sh resolved HOST_IP`. Replace `HOST_IP` with the reachable dashboard address. With the test's QEMU user networking, this was `10.0.2.2`.

## Results

With an 80 ms deadline, the baseline missed 32 of 36 deadlines and the resolved mode missed none. The [evidence folder](evidence/) includes the six measured trial CSVs, the experiment conditions and screenshots.

The Git commits document the import of an already-tested project and the addition of its measured evidence. 