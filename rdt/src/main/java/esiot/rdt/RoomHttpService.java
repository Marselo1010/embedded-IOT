package esiot.rdt;

import io.vertx.core.AbstractVerticle;
import io.vertx.core.http.HttpMethod;
import io.vertx.core.http.HttpServerResponse;
import io.vertx.core.json.JsonArray;
import io.vertx.core.json.JsonObject;
import io.vertx.ext.web.Router;
import io.vertx.ext.web.RoutingContext;
import io.vertx.ext.web.handler.BodyHandler;
import io.vertx.ext.web.handler.CorsHandler;

/*
 * HTTP API of the digital twin (based on lab-12 DataService).
 *
 * GET  /api/room                     -> current state of the room
 * GET  /api/room/history             -> temperature history (last samples)
 * POST /api/room/light   {"light":"on"|"off"}
 * POST /api/room/door    {"door":"locked"|"unlocked"}
 * POST /api/room/alarm   {"alarm":true|false}
 */
public class RoomHttpService extends AbstractVerticle {

	/* the RPT is considered offline if no state is received for this time */
	private static final long OFFLINE_TIMEOUT = 10000;

	private final int port;
	private final RoomState roomState;
	private final MqttAgent mqttAgent;

	public RoomHttpService(int port, RoomState roomState, MqttAgent mqttAgent) {
		this.port = port;
		this.roomState = roomState;
		this.mqttAgent = mqttAgent;
	}

	@Override
	public void start() {
		Router router = Router.router(vertx);
		/* CORS: the dashboard is served from a different origin */
		router.route().handler(CorsHandler.create("*")
				.allowedMethod(HttpMethod.GET)
				.allowedMethod(HttpMethod.POST)
				.allowedHeader("Content-Type"));
		router.route().handler(BodyHandler.create());
		router.get("/api/room").handler(this::handleGetState);
		router.get("/api/room/history").handler(this::handleGetHistory);
		router.post("/api/room/light").handler(this::handleLight);
		router.post("/api/room/door").handler(this::handleDoor);
		router.post("/api/room/alarm").handler(this::handleAlarm);
		vertx
			.createHttpServer()
			.requestHandler(router)
			.listen(port);

		log("Service ready on port: " + port);
	}

	private void handleGetState(RoutingContext routingContext) {
		long lastUpdate = roomState.getLastUpdate();
		JsonObject state = new JsonObject()
			.put("temperature", roomState.getTemperature())
			.put("light", roomState.isLightOn() ? "on" : "off")
			.put("door", roomState.isDoorLocked() ? "locked" : "unlocked")
			.put("presence", roomState.isSomebodyPresent())
			.put("lightIntensity", roomState.getLightIntensity())
			.put("alarm", roomState.isAlarmActive())
			.put("intrusion", roomState.isIntrusionDetected())
			.put("online", lastUpdate != 0 && System.currentTimeMillis() - lastUpdate < OFFLINE_TIMEOUT)
			.put("lastUpdate", lastUpdate);
		sendJson(routingContext, state.encodePrettily());
	}

	private void handleGetHistory(RoutingContext routingContext) {
		JsonArray arr = new JsonArray();
		for (DataPoint p : roomState.getTempHistory()) {
			arr.add(new JsonObject()
				.put("time", p.getTime())
				.put("value", p.getValue()));
		}
		sendJson(routingContext, arr.encodePrettily());
	}

	private void handleLight(RoutingContext routingContext) {
		JsonObject body = getBody(routingContext);
		String light = body == null ? null : body.getString("light");
		if (!"on".equals(light) && !"off".equals(light)) {
			sendError(400, routingContext.response());
			return;
		}
		log("Light command: " + light);
		mqttAgent.sendLight("on".equals(light));
		routingContext.response().setStatusCode(200).end();
	}

	private void handleDoor(RoutingContext routingContext) {
		JsonObject body = getBody(routingContext);
		String door = body == null ? null : body.getString("door");
		if (!"locked".equals(door) && !"unlocked".equals(door)) {
			sendError(400, routingContext.response());
			return;
		}
		/* while the ALARM mode is active the door must stay locked */
		if ("unlocked".equals(door) && roomState.isAlarmActive()) {
			sendError(409, routingContext.response());
			return;
		}
		log("Door command: " + door);
		mqttAgent.sendDoorLocked("locked".equals(door));
		routingContext.response().setStatusCode(200).end();
	}

	private void handleAlarm(RoutingContext routingContext) {
		JsonObject body = getBody(routingContext);
		Boolean alarm = body == null ? null : body.getBoolean("alarm");
		if (alarm == null) {
			sendError(400, routingContext.response());
			return;
		}
		log("ALARM mode: " + (alarm ? "on" : "off"));
		roomState.setAlarmActive(alarm);
		/* setting the ALARM mode locks the door */
		if (alarm) {
			mqttAgent.sendDoorLocked(true);
		}
		routingContext.response().setStatusCode(200).end();
	}

	/* returns null if the body is missing or is not valid JSON */
	private JsonObject getBody(RoutingContext routingContext) {
		try {
			return routingContext.getBodyAsJson();
		} catch (Exception e) {
			return null;
		}
	}

	private void sendJson(RoutingContext routingContext, String json) {
		routingContext.response()
			.putHeader("content-type", "application/json")
			.end(json);
	}

	private void sendError(int statusCode, HttpServerResponse response) {
		response.setStatusCode(statusCode).end();
	}

	private void log(String msg) {
		System.out.println("[HTTP] " + msg);
	}
}
