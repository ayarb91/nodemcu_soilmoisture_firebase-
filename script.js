// Firebase Configuration
const firebaseConfig = {
    apiKey: "xxxxxxxxxxxxxxxxxxxxxxx",
    authDomain: "xxxxxxxxxxxxxxxxxxxxxxx",
    databaseURL: "xxxxxxxxxxxxxxxxxxxxxxx",
    projectId: "xxxxxxxxxxxxxxxxxxxxxxx",
    storageBucket: "xxxxxxxxxxxxxxxxxxxxxxxxx",
    messagingSenderId: "xxxxxxxxxxxxxxxxxxxxxxxx",
    appId: "xxxxxxxxxxxxxxxxxxxxxxxx"
};

// Initialize Firebase
firebase.initializeApp(firebaseConfig);
const database = firebase.database();

// Reference to your sensor path

const moistureRef = database.ref('sensor/humidity_percent');

// Listen for data changes
moistureRef.on('value', (snapshot) => {
    const value = snapshot.val();
    const display = document.getElementById('moisture-val');
    const status = document.getElementById('status-indicator');
    
    display.innerText = `${value}%`;

    // Logic for status messages
  if (value < 30) {
    
    status.innerText = "Dry Soil 🏜️";
    status.style.color = "#ff4757"; 
} else if (value >= 30 && value <= 70) {
  
    status.innerText = "Perfect Moisture ✨";
    status.style.color = "#2ed573"; 
} else {
    
    status.innerText = "Too Much Water 💧";
    status.style.color = "#1e90ff"; 
}

    // Update timestamp
    const now = new Date();
    document.getElementById('update-time').innerText = "Last update: " + now.toLocaleTimeString();
});