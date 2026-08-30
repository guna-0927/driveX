class Booking {
    constructor(vehicle, days) {
        this.vehicle = vehicle;
        this.days = days;
        this.total = vehicle.price * days;
    }

    getTotal() {
        return this.total;
    }
}
if(days <=0){
    alert("Enter valid days");
}