package esiot.rdt;

class DataPoint {
	private float value;
	private long time;
	private String place;
	
	public DataPoint(float value, long time, String place) {
		this.value = value;
		this.time = time;
		this.place = place;
	}
	
	public float getValue() {
		return value;
	}
	
	public long getTime() {
		return time;
	}
	
	public String getPlace() {
		return place;
	}
}
