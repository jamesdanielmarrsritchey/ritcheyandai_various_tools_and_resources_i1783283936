function formatCurrentDateTime(formatName) {
    var now = new Date();
    if (formatName == "date") { return now.toLocaleDateString(); }
    if (formatName == "time") { return now.toLocaleTimeString(); }
    if (formatName == "iso") { return now.toISOString(); }
    if (formatName == "utc") { return now.toUTCString(); }
    if (formatName == "unix") { return Math.floor(now.getTime() / 1000).toString(); }
    if (formatName == "unix-ms") { return now.getTime().toString(); }
    return now.toLocaleString();
}
function displayCurrentDateTime() {
    var formatName = document.getElementById("time-format").value;
    document.getElementById("time-output").textContent = formatCurrentDateTime(formatName);
}
