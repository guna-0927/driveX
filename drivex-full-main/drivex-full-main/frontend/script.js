// ===============================
// 🌍 GLOBAL BASE URL (IMPORTANT)
// ===============================
const BASE_URL = "https://drivex-0t07.onrender.com";

// ===============================
// 🚗 GLOBAL APP STATE
// ===============================
const App = {
  init() {
    this.loadBookingPage();
    this.highlightActiveNav();
    console.log("SCRIPT LOADED");
  },

  highlightActiveNav() {
    const buttons = document.querySelectorAll(".nav-links button");
    buttons.forEach((btn) => {
      btn.addEventListener("click", () => {
        buttons.forEach((b) => b.classList.remove("active"));
        btn.classList.add("active");
      });
    });
  },

  toggleMenu() {
    const sidebar = document.getElementById("sidebar");
    const overlay = document.getElementById("overlay");

    if (!sidebar) return;

    const isOpen = sidebar.style.left === "0px";

    sidebar.style.left = isOpen ? "-300px" : "0px";
    if (overlay) overlay.style.display = isOpen ? "none" : "block";
  },

  showSection(section) {
    const home = document.getElementById("home-section");
    const bookings = document.getElementById("bookingsSection");

    if (!home || !bookings) return;

    home.style.display = "none";
    bookings.style.display = "none";

    if (section === "home") home.style.display = "block";

    if (section === "bookings") {
      bookings.style.display = "block";
      this.loadBookings();
    }
  },

  goToVehicles() {
    window.location.href = "vehicles.html";
  },

  goToHost() {
    window.location.href = "host.html";
  },

  // ===============================
  // 📦 BOOKING PAGE
  // ===============================
  loadBookingPage() {
    const params = new URLSearchParams(window.location.search);

    const name = params.get("name");
    const price = params.get("price");
    const image = params.get("image");

    if (document.getElementById("vehicleName")) {
      document.getElementById("vehicleName").innerText = name || "";
      document.getElementById("price").innerText = price || "0";

      const img = document.getElementById("vehicleImg");
      if (img && image) img.src = image;
    }
  },

  calculateTotal() {
    const d = parseInt(document.getElementById("days").value) || 0;
    const p = parseInt(document.getElementById("price").innerText) || 0;

    document.getElementById("total").innerText = d > 0 ? d * p : 0;
  },

  goToPayment() {
    const days = document.getElementById("days").value;
    const name = document.getElementById("vehicleName").innerText;
    const price = document.getElementById("price").innerText;

    if (days > 0) {
      const total = days * price;
      window.location.href = `payment.html?name=${name}&total=${total}&days=${days}`;
    } else {
      alert("Enter valid days");
    }
  },

  // ===============================
  // 💳 PAYMENT (FIXED)
  // ===============================
  completePayment(method) {
    const params = new URLSearchParams(window.location.search);

    const name = params.get("name");
    const total = params.get("total");

    fetch(BASE_URL + "/book", {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({
        vehicle: name,
        amount: total,
        method: method,
        date: new Date().toLocaleString(),
      }),
    })
      .then((res) => res.text())
      .then(() => {
        window.location.href = `success.html?name=${name}&total=${total}&method=${method}`;
      })
      .catch(() => alert("Server not working!"));
  },

  // ===============================
  // 📜 BOOKINGS (FIXED)
  // ===============================
  loadBookings() {
    const container = document.getElementById("bookingList");
    if (!container) return;

    fetch(BASE_URL + "/bookings")
      .then((res) => res.json())
      .then((data) => {
        if (!data || data.length === 0) {
          container.innerHTML = "<p>No bookings yet</p>";
          return;
        }

        container.innerHTML = data
          .map(
            (b, index) => `
            <div class="booking-box">
        <h2>🚗 ${b.vehicle || "Unknown Car"}</h2>
        <p>💰 ₹${b.amount || "0"}</p>
        <p>💳 ${b.method || "N/A"}</p>
        <p>📅 ${b.date || "N/A"}</p>

                <button onclick="deleteBooking(${index})">❌ Delete</button>
            </div>
          `,
          )
          .join("");
      })
      .catch(() => {
        container.innerHTML = "<p>Error loading bookings</p>";
      });
  },
};

// ===============================
// 🚀 INIT
// ===============================
window.onload = () => {
  App.init();
};

// ===============================
// ❌ DELETE BOOKING (FIXED)
// ===============================
function deleteBooking(index) {
  fetch(BASE_URL + "/deleteOne", {
    method: "POST",
    headers: {
      "Content-Type": "application/json",
    },
    body: JSON.stringify({ id: index }),
  })
    .then((res) => res.text())
    .then(() => {
      alert("Deleted!");
      App.loadBookings();
    })
    .catch(() => alert("Delete failed"));
}

// ===============================
// 🔧 GLOBAL FUNCTIONS
// ===============================
function toggleFAQ(el) {
  const answer = el.querySelector(".faq-answer");
  answer.style.display = answer.style.display === "block" ? "none" : "block";
}

function goToVehicles() {
  App.goToVehicles();
}

function goToHost() {
  App.goToHost();
}

function showSection(section) {
  App.showSection(section);
}

function toggleMenu() {
  App.toggleMenu();
}

function logout() {
  localStorage.clear();
  window.location.href = "auth.html";
}

// ===============================
// 🌍 GLOBAL EXPORTS
// ===============================
window.logout = logout;
window.toggleMenu = toggleMenu;
window.showSection = showSection;
window.goToVehicles = goToVehicles;
window.goToHost = goToHost;

window.book = function (name, price, image) {
  window.location.href = `booking.html?name=${name}&price=${price}&image=${image}`;
};
