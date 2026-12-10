@echo off
setlocal
if /i "%~1"=="baseline" goto run
if /i "%~1"=="resolved" goto run
echo Usage: %~nx0 baseline ^| resolved
exit /b 2
:run
set "MODE=%~1"
set "TARGET=192.168.56.102"
set "QLOCAL=%USERPROFILE%\QNX_Irrigation_Windows_Target"
set "RUN=/data/live-%MODE%-%RANDOM%-%RANDOM%"
echo Running %MODE% on the local QNX OS 8.0.0 VM...
"%SystemRoot%\System32\OpenSSH\ssh.exe" -o BatchMode=yes -o ConnectTimeout=6 -o MACs=hmac-sha2-256 -o IdentitiesOnly=yes -o StrictHostKeyChecking=yes -o "UserKnownHostsFile=%QLOCAL%\demo_known_hosts" -i "%QLOCAL%\demo_host_ed25519" root@%TARGET% "set -e; uname -srm; mkdir %RUN%; cp /data/windows-20261211-003540/sensor_node /data/windows-20261211-003540/ipc_security_broker /data/windows-20261211-003540/telemetry_genai_client /data/windows-20261211-003540/run_demo.sh %RUN%/; cd %RUN%; chmod 755 sensor_node ipc_security_broker telemetry_genai_client; sh run_demo.sh %MODE% 192.168.56.1"
exit /b %errorlevel%
