# 🚗 DriveX - Vehicle Rental Web Application

## 📌 Overview
DriveX is a full-stack vehicle rental web application that allows users to browse vehicles, book them, make payments, and manage bookings. The system is built using a custom C++ backend with socket programming and a responsive frontend using HTML, CSS, and JavaScript.

---

## 🚀 Features

- 🚗 Browse vehicles (cars & bikes)
- 📦 Book vehicles with selected days
- 💳 Payment simulation (UPI/Card)
- 📜 View all bookings
- ❌ Delete bookings
- 🏠 Become a host (register vehicles)
- 🌐 Live deployment (Render + Netlify)

---

## 🛠️ Tech Stack

### 🔹 Frontend
- HTML  
- CSS  
- JavaScript  

### 🔹 Backend
- C++ (Socket Programming)  
- HTTP over TCP  

### 🔹 Storage
- File-based storage (`bookings.txt`, `hosts.txt`)  

### 🔹 Deployment
- Backend: Render  
- Frontend: Netlify  

---

## ⚙️ How It Works

1. User interacts with the frontend (UI)  
2. Frontend sends HTTP requests using `fetch()`  
3. Backend receives requests via sockets  
4. Backend processes request and reads/writes data to files  
5. Response is sent back as JSON  
6. Frontend updates UI dynamically  

---

## 📡 API Endpoints

| Method | Endpoint        | Description              |
|--------|---------------|--------------------------|
| POST   | /book         | Create a booking         |
| GET    | /bookings     | Get all bookings         |
| POST   | /deleteOne    | Delete a booking         |
| POST   | /registerHost | Register a host          |
| GET    | /hosts        | Get all hosts            |

---

## 🧠 OOP Concepts Used

Although implemented in procedural C++, the project applies OOP principles conceptually:

- **Encapsulation** → Functions like `extract()` hide internal logic  
- **Abstraction** → APIs hide backend complexity  
- **Modularity** → Separate frontend, backend, and storage  
- **Reusability** → Common functions reused  
- **Loose Coupling** → Frontend and backend communicate via APIs  

---

## 📂 Project Structure
DriveX/
│
├── frontend/
│   ├── index.html
│   ├── vehicles.html
│   ├── booking.html
│   ├── payment.html
│   ├── script.js
│   └── style.css
│
├── backend/
│   ├── server.cpp
│   ├── bookings.txt
│   └── hosts.txt
│
└── README.md

---

## ▶️ How to Run Locally

### 🔹 Backend
```bash
g++ server.cpp -o server
./server
🔹 Frontend

Open index.html in your browser

⸻

🌍 Deployment
	•	Backend deployed on Render
	•	Frontend deployed on Netlify

⸻

⚠️ Limitations
	•	Uses file storage instead of database
	•	No authentication system
	•	Basic error handling

⸻

🚀 Future Improvements
	•	Add database (MongoDB/MySQL)
	•	Add login system
	•	Real payment gateway
	•	Convert to full OOP using classes
	•	Improve UI/UX

⸻

👨‍💻 Author

Uday Kiran Malothu

⸻

⭐ Conclusion

DriveX demonstrates a complete full-stack system using C++ backend and modern frontend technologies, showcasing strong understanding of backend logic, networking, and API integration.
---

