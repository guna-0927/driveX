class App {
    constructor() {
        this.vehicles = [
            new Car(1, "Swift", 2500),
            new Car(2, "Creta", 4000),
            new Bike(3, "Royal Enfield", 1500)
        ];
    }

    renderVehicles() {
        let container = document.getElementById("vehicles-grid");

        container.innerHTML = this.vehicles.map(v => `
            <div class="vehicle-card">
                <h3>${v.name}</h3>
                <p>₹${v.price}/day</p>
                <button onclick="app.book(${v.id})">Book</button>
            </div>
        `).join("");
    }

    book(id) {
        let vehicle = this.vehicles.find(v => v.id === id);
        let days = prompt("Enter days:");
        let booking = new Booking(vehicle, days);

        alert("Total = ₹" + booking.getTotal());
    }

    showView(view) {
        document.getElementById("vehicles-section").classList.remove("hidden");
        this.renderVehicles();
    }
}

const app = new App();