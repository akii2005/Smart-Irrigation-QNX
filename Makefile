# Run on host with QNX SDP environment loaded. Override VARIANT for another target.
VARIANT ?= gcc_ntox86_64
CC = qcc
CFLAGS = -V$(VARIANT) -std=gnu11 -O2 -Wall -Wextra
OUT = bin
all: $(OUT)/sensor_node $(OUT)/ipc_security_broker $(OUT)/telemetry_genai_client
$(OUT):
	mkdir -p $(OUT)
$(OUT)/sensor_node: src/sensor_node.c src/sensor.c src/actuator.c src/stress.c src/common.h src/node.h | $(OUT)
	$(CC) $(CFLAGS) src/sensor_node.c src/sensor.c src/actuator.c src/stress.c -o $@
$(OUT)/ipc_security_broker: src/ipc_security_broker.c src/common.h | $(OUT)
	$(CC) $(CFLAGS) $< -o $@
$(OUT)/telemetry_genai_client: src/telemetry_genai_client.c src/common.h | $(OUT)
	$(CC) $(CFLAGS) $< -o $@ -lsocket
clean:
	rm -rf $(OUT)
