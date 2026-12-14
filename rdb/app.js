/*
 * Room Digital Twin Dashboard: polls the RDT HTTP API and sends commands.
 */

const API = "http://localhost:8080/api/room";

/* Keeps track of the last state. When the buttons will be clicked, 
  they'll send the opposite value*/
let state = null;

/* reads the current state of the room (every second) */
function updateState() {
  fetch(API)
    .then(res => res.json())
    .then(s => {
      state = s;
      document.getElementById("online").textContent = s.online ? "online" : "offline";
      document.getElementById("temperature").textContent = s.temperature.toFixed(1) + " °C";
      document.getElementById("light").textContent = s.light;
      document.getElementById("door").textContent = s.door;
      document.getElementById("presence").textContent = s.presence ? "qualcuno" : "nessuno";
      document.getElementById("light-intensity").textContent = Math.round(s.lightIntensity * 100) + " %";
      document.getElementById("alarm").textContent = s.alarm ? "attivo" : "disattivo";
      document.getElementById("alarm-banner").hidden = !s.intrusion;
    })
    .catch(() => {
      document.getElementById("online").textContent = "backend non raggiungibile";
    });
}

/* sends a command to the RDT */
function send(path, body) {
  fetch(API + path, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify(body)
  }).then(res => {
    if (res.status === 409) {
      alert("Con l'ALARM attivo la porta non può essere aperta");
    }
  });
}

function toggleLight() {
  send("/light", { light: state.light === "on" ? "off" : "on" });
}

function toggleDoor() {
  send("/door", { door: state.door === "locked" ? "unlocked" : "locked" });
}

function toggleAlarm() {
  send("/alarm", { alarm: !state.alarm });
}

/* temperature history chart (every 5 seconds) */
const chart = new Chart(document.getElementById("chart"), {
  type: "line",
  data: { labels: [], datasets: [{ label: "Temperatura (°C)", data: [], pointRadius: 0 }] },
  options: { animation: false, maintainAspectRatio: false }
});

function updateHistory() {
  fetch(API + "/history")
    .then(res => res.json())
    .then(points => {
      chart.data.labels = points.map(p => new Date(p.time).toLocaleTimeString());
      chart.data.datasets[0].data = points.map(p => p.value);
      chart.update();
    });
}

updateState();
updateHistory();
setInterval(updateState, 1000);
setInterval(updateHistory, 5000);
