// web_page.h

const char custom_index_html[] = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <title>ESP32 Control Panel</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    
    body {
      font-family: 'Segoe UI', Arial, sans-serif;
      background: #0a0a0a;
      color: #eee;
      height: 100vh;
      overflow: hidden;
      display: flex;
    }
    
    /* ===== LEFT COLUMN - VIDEO ===== */
    .video-section {
      flex: 1;
      display: flex;
      align-items: center;
      justify-content: center;
      background: #000;
      padding: 15px;
      border-right: 1px solid #222;
    }
    
    #stream-container {
      width: 100%;
      height: 100%;
      display: flex;
      align-items: center;
      justify-content: center;
    }
    
    #stream {
      max-width: 100%;
      max-height: 100%;
      display: none;
      border: 2px solid #333;
      border-radius: 8px;
      object-fit: contain;
      background: #000;
    }
    #stream.active { display: block; }
    
    #stream-placeholder {
      width: 100%;
      height: 100%;
      max-width: 640px;
      max-height: 480px;
      background: #111;
      border: 2px dashed #333;
      border-radius: 8px;
      display: flex;
      align-items: center;
      justify-content: center;
      color: #666;
      font-size: 14px;
      text-align: center;
      padding: 20px;
    }
    
    /* ===== RIGHT COLUMN - CONTROLS ===== */
    .control-section {
      width: 380px;
      background: #121212;
      padding: 20px;
      display: flex;
      flex-direction: column;
      gap: 16px;
      overflow-y: auto;
      border-left: 1px solid #222;
    }
    
    .panel-card {
      background: #1a1a1a;
      border-radius: 10px;
      padding: 16px;
      border: 1px solid #2a2a2a;
    }
    
    .section-title {
      font-size: 12px;
      color: #777;
      text-transform: uppercase;
      letter-spacing: 1.2px;
      margin-bottom: 12px;
      font-weight: 600;
    }
    
    /* Stream buttons */
    .stream-buttons {
      display: flex;
      gap: 10px;
    }
    .btn {
      flex: 1;
      padding: 10px;
      font-size: 13px;
      font-weight: 600;
      cursor: pointer;
      border: none;
      border-radius: 6px;
      color: white;
      background: #2a2a2a;
      transition: background 0.15s;
    }
    .btn:hover:not(:disabled) { background: #3a3a3a; }
    .btn:disabled { opacity: 0.4; cursor: not-allowed; }
    .btn-start { background: #1976D2; }
    .btn-start:hover:not(:disabled) { background: #1565C0; }
    .btn-stop { background: #c62828; }
    .btn-stop:hover:not(:disabled) { background: #b71c1c; }
    
    /* D-Pad */
    .dpad {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      grid-template-rows: repeat(3, 1fr);
      gap: 6px;
      width: 160px;
      margin: 0 auto;
    }
    .dpad-btn {
      width: 50px;
      height: 50px;
      border: 2px solid #444;
      border-radius: 8px;
      background: #252525;
      color: #fff;
      font-size: 18px;
      font-weight: bold;
      cursor: pointer;
      transition: all 0.1s;
      display: flex;
      align-items: center;
      justify-content: center;
      user-select: none;
    }
    .dpad-btn:hover { background: #353535; border-color: #666; }
    .dpad-btn:active { 
      background: #1976D2; 
      border-color: #42A5F5;
      transform: scale(0.97);
    }
    .dpad-btn:disabled { opacity: 0.3; cursor: not-allowed; }
    .dpad-up { grid-column: 2; grid-row: 1; }
    .dpad-left { grid-column: 1; grid-row: 2; }
    .dpad-center { grid-column: 2; grid-row: 2; background: #1a1a1a; border-style: dashed; cursor: default; color: #555; }
    .dpad-right { grid-column: 3; grid-row: 2; }
    .dpad-down { grid-column: 2; grid-row: 3; }
    
    /* Emergency Stop */
    .stop-all-btn {
      width: 100%;
      padding: 14px;
      font-size: 14px;
      font-weight: 700;
      background: #c62828;
      color: white;
      border: none;
      border-radius: 8px;
      cursor: pointer;
      transition: all 0.15s;
      text-transform: uppercase;
      letter-spacing: 0.5px;
    }
    .stop-all-btn:hover { background: #b71c1c; }
    .stop-all-btn:active { transform: scale(0.99); }
    
    /* Status bar */
    .status {
      margin-top: auto;
      padding: 10px 14px;
      background: #151515;
      border-radius: 8px;
      font-size: 12px;
      color: #777;
      display: flex;
      align-items: center;
      gap: 8px;
    }
    .status-dot {
      width: 9px;
      height: 9px;
      border-radius: 50%;
      background: #444;
      flex-shrink: 0;
    }
    .status-dot.connected { background: #43A047; box-shadow: 0 0 6px rgba(67,160,71,0.6); }
    
    /* Servo Slider */
    .slider-wrap {
      display: flex;
      flex-direction: column;
      gap: 8px;
      margin-bottom: 10px;
    }
    .slider-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
    }
    .slider-val {
      font-size: 16px;
      font-weight: bold;
      color: #42A5F5;
      min-width: 45px;
      text-align: right;
    }
    #servoSlider {
      width: 100%;
      height: 20px;
      -webkit-appearance: none;
      background: #2a2a2a;
      border-radius: 4px;
      outline: none;
    }
    #servoSlider::-webkit-slider-thumb {
      -webkit-appearance: none;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: #42A5F5;
      cursor: pointer;
      border: 2px solid #1a1a1a;
    }
    .slider-marks {
      display: flex;
      justify-content: space-between;
      font-size: 10px;
      color: #555;
      margin-top: -4px;
    }
    .servo-info {
      font-size: 12px;
      color: #888;
      background: #151515;
      padding: 8px;
      border-radius: 6px;
      font-family: monospace;
    }
    .servo-info span { color: #42A5F5; }
    .servo-info span::before { content: '['; color: #555; }
    .servo-info span::after { content: ']'; color: #555; }
    
    /* Keyboard hint */
    .hint {
      font-size: 11px;
      color: #555;
      text-align: center;
      padding-top: 8px;
      border-top: 1px solid #2a2a2a;
    }
    .hint kbd {
      background: #333;
      padding: 2px 6px;
      border-radius: 4px;
      font-family: monospace;
      margin: 0 2px;
    }
    
    /* Command Status */
    .command-status {
      font-size: 11px;
      color: #666;
      text-align: center;
      padding: 8px;
      margin-top: 8px;
      background: #151515;
      border-radius: 6px;
      font-family: monospace;
    }
    .command-status span {
      color: #42A5F5;
    }
  </style>
</head>
<body>

  <!-- LEFT: Video -->
  <div class="video-section">
    <div id="stream-container">
      <img id="stream" src="" alt="Stream">
      <div id="stream-placeholder">Нажмите «СТАРТ»<br>для запуска видеопотока</div>
    </div>
  </div>

  <!-- RIGHT: Controls -->
  <div class="control-section">
    
    <!-- Stream Control -->
    <div class="panel-card">
      <div class="section-title">Видеопоток</div>
      <div class="stream-buttons">
        <button class="btn btn-start" id="startBtn" onclick="startStream()">СТАРТ</button>
        <button class="btn btn-stop" id="stopBtn" onclick="stopStream()" disabled>СТОП</button>
      </div>
    </div>
    
    <!-- D-Pad Movement -->
    <div class="panel-card">
      <div class="section-title">Управление</div>
      <div class="dpad">
        <button class="dpad-btn dpad-up" onclick="sendMotor('forward')" title="Вперед (GPIO12=HIGH)">▲</button>
        <button class="dpad-btn dpad-left" onclick="sendMotor('left')" title="Налево (GPIO13=HIGH)">◀</button>
        <div class="dpad-btn dpad-center">●</div>
        <button class="dpad-btn dpad-right" onclick="sendMotor('right')" title="Направо (GPIO12+13=HIGH)">▶</button>
        <button class="dpad-btn dpad-down" onclick="sendMotor('backward')">▼</button>
      </div>
      <div class="command-status" id="cmdStatus">Последняя команда: —</div>
      <div class="hint">
        Клавиши: <kbd>W</kbd><kbd>A</kbd><kbd>S</kbd><kbd>D</kbd> или стрелки · <kbd>Пробел</kbd> — стоп
      </div>
    </div>
    
    <!-- Emergency Stop -->
    <div class="panel-card">
      <div class="section-title">Аварийная остановка</div>
      <button class="stop-all-btn" onclick="stopAll()">⏹ СТОП ВСЕ МОТОРЫ</button>
    </div>
    
    <!-- Servo Slider -->
    <div class="panel-card">
      <div class="section-title">Сервопривод</div>
      <div class="slider-wrap">
        <div class="slider-row">
          <span>Позиция:</span>
          <span class="slider-val" id="servoVal">90°</span>
        </div>
        <input type="range" id="servoSlider" min="0" max="180" value="90" oninput="updateServo(this.value); setServo(this.value)">
        <div class="slider-marks">
          <span>0°</span><span>90°</span><span>180°</span>
        </div>
    </div>
    
    <!-- Status -->
    <div class="status">
      <div class="status-dot" id="statusDot"></div>
      <span id="statusText">Подключение...</span>
    </div>
    
  </div>

  <script>
    const stream = document.getElementById('stream');
    const placeholder = document.getElementById('stream-placeholder');
    const startBtn = document.getElementById('startBtn');
    const stopBtn = document.getElementById('stopBtn');
    const statusDot = document.getElementById('statusDot');
    const statusText = document.getElementById('statusText');
    const cmdStatus = document.getElementById('cmdStatus');
    
    let streamActive = false;
    const baseURL = 'http://' + location.hostname + ':80';
    const streamURL = 'http://' + location.hostname + ':81';
    
    const COMMANDS = {
      'stop':      { gpio: [0,0,0,0], text: 'СТОП', hex: '0x0' },
      'forward':   { gpio: [1,0,0,0], text: 'ВПЕРЕД', hex: '0x1' },
      'left':      { gpio: [0,1,0,0], text: 'НАЛЕВО', hex: '0x2' },
      'right':     { gpio: [1,1,0,0], text: 'НАПРАВО', hex: '0x3' },
      'backward':  { gpio: [0,0,0,0], text: 'НАЗАД', hex: '0x0' }
    };
    
    // ===== UI Helpers =====
    function setStatus(online, msg) {
      statusDot.classList.toggle('connected', online);
      statusText.textContent = msg;
    }
    
    function showCommand(cmd) {
      const c = COMMANDS[cmd];
      if (c) {
        cmdStatus.innerHTML = `Команда: <span>${c.text}</span> | GPIO: <span>${c.gpio.join('')}</span> | <span>${c.hex}</span>`;
      }
    }
    
    // ===== Stream =====
    function startStream() {
      stream.src = streamURL + '/stream?t=' + Date.now();
      stream.classList.add('active');
      placeholder.style.display = 'none';
      startBtn.disabled = true;
      stopBtn.disabled = false;
      streamActive = true;
      setStatus(true, 'Видеопоток активен');
    }
    
    function stopStream() {
      stream.src = '';
      stream.classList.remove('active');
      placeholder.style.display = 'flex';
      startBtn.disabled = false;
      stopBtn.disabled = true;
      streamActive = false;
    }
    
    stream.onerror = () => {
      if (streamActive) {
        setTimeout(() => {
          if (streamActive) stream.src = streamURL + '/stream?t=' + Date.now();
        }, 1500);
      }
    };
    
    // ===== Motor Control =====
    function sendMotor(dir) {
      showCommand(dir);
      fetch(baseURL + '/motor?cmd=' + dir).catch(()=>{});
    }
    
    function stopAll() {
      showCommand('stop');
      fetch(baseURL + '/motor?cmd=stop').catch(()=>{});
      const btn = document.querySelector('.stop-all-btn');
      btn.style.background = '#8b0000';
      setTimeout(() => btn.style.background = '', 120);
    }
    
    // ===== Servo Slider =====
    function updateServo(val) {
      val = parseInt(val);
      document.getElementById('servoVal').textContent = val + '°';
    }
    
    function setServo() {
      let val = parseInt(document.getElementById('servoSlider').value);
      fetch(baseURL + '/servo?pos=' + val).catch(()=>{});
    }
    
    // ===== Keyboard Input =====
    let currentServoPos = 90;
    
    document.addEventListener('keydown', (e) => {
      if (e.repeat) return;
      const k = e.key.toLowerCase();
      
      if (['arrowleft', 'arrowright'].includes(k)) {
        e.preventDefault();
        currentServoPos = Math.max(0, Math.min(180, currentServoPos + (k === 'arrowleft' ? -5 : 5)));
        document.getElementById('servoSlider').value = currentServoPos;
        updateServo(currentServoPos);
        setServo(currentServoPos);
        return;
      }
      
      if (['w','a','s','d','arrowup','arrowdown',' '].includes(k)) {
        e.preventDefault();
      }
      if (k === 'w' || k === 'arrowup') sendMotor('forward');
      else if (k === 's' || k === 'arrowdown') sendMotor('backward');
      else if (k === 'a') sendMotor('left');
      else if (k === 'd') sendMotor('right');
      else if (k === ' ' || k === 'escape') stopAll();
    });
    
    // ===== Connection Polling =====
    function pollStatus() {
      fetch(baseURL + '/status', {cache: 'no-store'})
        .then(r => r.json())
        .then(data => {
          setStatus(true, 'Устройство подключено');
        })
        .catch(() => setStatus(false, 'Нет связи с устройством'));
    }
    
    setInterval(pollStatus, 2500);
    pollStatus();
    
    console.log('[UI] Split-screen control panel ready');
  </script>
</body>
</html>
)rawliteral";
