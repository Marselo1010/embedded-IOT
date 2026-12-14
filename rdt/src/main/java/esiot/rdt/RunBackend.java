package esiot.rdt;

import io.vertx.core.Vertx;

/*
 * Room Digital Twin service:
 * - MqttAgent: twinning with the RPT via MQTT
 * - RoomHttpService: HTTP API for the dashboard
 * - SmartController: T1 / T2 / ALARM rules
 * All of them share the same RoomState.
 */
public class RunBackend {
	static final int PORT = 8080;

	public static void main(String[] args) throws Exception {
		RoomState state = new RoomState();

		MqttAgent agent = new MqttAgent(state);
		agent.start();

		Vertx vertx = Vertx.vertx();
		vertx.deployVerticle(new RoomHttpService(PORT, state, agent));
		vertx.deployVerticle(new SmartController(state, agent));
	}
}
