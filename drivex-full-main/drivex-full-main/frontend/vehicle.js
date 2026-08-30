class Vehicle {
    constructor(id, name, price) {
        this.id = id;
        this.name = name;
        this.price = price;
    }

    getInfo() {
        return {
            id: this.id,
            name: this.name,
            price: this.price
        };
    }
}

class Car extends Vehicle {
    getType() {
        return "Car";
    }
}

class Bike extends Vehicle {
    getType() {
        return "Bike";
    }
}