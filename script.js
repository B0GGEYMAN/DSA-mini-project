// JavaScript code to manage the queue system
const clientForm = document.getElementById("clientForm");
const clientTable = document.getElementById("clientTable").querySelector("tbody");

const clients = []; // Array to hold the clients (queue)

// Function to calculate dates
function getDateOffset(offsetYears) {
    const date = new Date();
    date.setFullYear(date.getFullYear() + offsetYears);

    // Build YYYY-MM-DD from the local date. toISOString() would give the UTC date,
    // which in India is still yesterday until 05:30.
    const month = String(date.getMonth() + 1).padStart(2, "0"); // getMonth() counts from 0
    const day = String(date.getDate()).padStart(2, "0");
    return `${date.getFullYear()}-${month}-${day}`;
}

// Function to add client to the queue
clientForm.addEventListener("submit", (e) => {
    e.preventDefault();

    const name = document.getElementById("name").value.trim();
    const policy = document.getElementById("policy").value;
    const nominee = document.getElementById("nominee").value.trim();

    const startDate = getDateOffset(0); // Today
    const maturityDate = getDateOffset(10); // 10 years from today

    // Add client to the queue
    const newClient = { name, policy, startDate, maturityDate, nominee };
    clients.push(newClient);
    displayClients();

    // Reset the form
    clientForm.reset();
});

// Function to display clients in the table
function displayClients() {
    clientTable.innerHTML = ""; // Clear table

    clients.forEach((client, index) => {
        const row = clientTable.insertRow();
        const details = [client.name, client.policy, client.startDate, client.maturityDate, client.nominee];

        // textContent shows the text exactly as typed. innerHTML would run any HTML inside a name.
        details.forEach((text) => {
            row.insertCell().textContent = text;
        });

        const button = document.createElement("button");
        button.className = "remove-btn";
        button.textContent = "Remove";
        button.addEventListener("click", () => removeClient(index));
        row.insertCell().appendChild(button);
    });
}

// Function to remove the first client in the queue
function removeClient(index) {
    clients.splice(index, 1); // Remove the client at the index
    displayClients(); // Refresh the table
}
