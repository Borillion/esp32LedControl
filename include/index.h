const char html_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Aquarium Controller</title>
  <style>
    body { font-family: Arial, sans-serif; background-color: #f4f4f4; text-align: center; padding: 20px; }
    h2 { color: #326C88; }
    .card { background: white; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); padding: 20px; max-width: 400px; margin: 10px auto; }
    .slidecontainer { margin: 20px 0; }
    input[type=range] { -webkit-appearance: none; width: 100%; height: 15px; border-radius: 5px; background: #d3d3d3; outline: none; }
    input[type=range]::-webkit-slider-thumb { -webkit-appearance: none; width: 25px; height: 25px; border-radius: 50%; background: #326C88; cursor: pointer; }
    .label-group { display: flex; justify-content: space-between; font-weight: bold; color: #555; }
  </style>
</head>
<body onload="initValues()">
  <h2>ESP32 Aquarium Control</h2>
  <div class="card">
    
    <div class="slidecontainer">
      <div class="label-group"><span>White Channel</span><span id="val_1">0</span></div>
      <input type="range" min="0" max="255" value="0" id="slider_1" oninput="updateLabel('val_1', this.value)" onchange="sendPWM()">
    </div>

    <div class="slidecontainer">
      <div class="label-group"><span>Color Channel</span><span id="val_2">0</span></div>
      <input type="range" min="0" max="255" value="0" id="slider_2" oninput="updateLabel('val_2', this.value)" onchange="sendPWM()">
    </div>

    <div class="slidecontainer">
      <div class="label-group"><span>Blue Channel</span><span id="val_3">0</span></div>
      <input type="range" min="0" max="255" value="0" id="slider_3" oninput="updateLabel('val_3', this.value)" onchange="sendPWM()">
    </div>

    <div class="slidecontainer">
      <div class="label-group"><span>Fan Speed</span><span id="val_4">0</span></div>
      <input type="range" min="0" max="255" value="0" id="slider_4" oninput="updateLabel('val_4', this.value)" onchange="sendPWM()">
    </div>

  </div>
<script>
  function initValues() {
    var xhr = new XMLHttpRequest();
    xhr.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        var parts = this.responseText.split(",");
        if(parts.length == 4) {
          setSlider("slider_1", "val_1", parts[0]);
          setSlider("slider_2", "val_2", parts[1]);
          setSlider("slider_3", "val_3", parts[2]);
          setSlider("slider_4", "val_4", parts[3]);
        }
      }
    };
    xhr.open("GET", "/getSlider", true);
    xhr.send();
  }
  function setSlider(sId, lId, val) {
    document.getElementById(sId).value = val;
    document.getElementById(lId).innerText = val;
  }
  function updateLabel(id, val) { document.getElementById(id).innerText = val; }
  function sendPWM() {
    var v1 = document.getElementById("slider_1").value;
    var v2 = document.getElementById("slider_2").value;
    var v3 = document.getElementById("slider_3").value;
    var v4 = document.getElementById("slider_4").value;
    var xhr = new XMLHttpRequest();
    xhr.open("GET", "setPWM?PWM1_val="+v1+"&PWM2_val="+v2+"&PWM3_val="+v3+"&PWM4_val="+v4, true);
    xhr.send();
  }
</script>
</body>
</html>
)=====";