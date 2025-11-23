var chatEl = document.getElementById('chat');
var selfId;
if (!dcObj.getTerminalInfo) {
	selfId = "123";
} else {
	var n = dcObj.getTerminalInfo();
	var selfId = JSON.parse(n).result[1];
}
var inputEl = document.getElementById('msgInput');
var sendBtn = document.getElementById('sendBtn');

function ajaxGet(url, callback) {
	var xhr = null;
	if (window.XMLHttpRequest) {
		xhr = new XMLHttpRequest();
	} else {
		xhr = new ActiveXObject("Microsoft.XMLHTTP");
	}
	xhr.onreadystatechange = function() {
		if (xhr.readyState == 4) {
			if (xhr.status == 200) {
				callback(xhr.responseText);
			}
		}
	};
	xhr.open("GET", url, true);
	xhr.send(null);
}

function ajaxPost(url, data, callback) {
	var xhr = null;
	if (window.XMLHttpRequest) {
		xhr = new XMLHttpRequest();
	} else {
		xhr = new ActiveXObject("Microsoft.XMLHTTP");
	}
	xhr.onreadystatechange = function() {
		if (xhr.readyState == 4) {
			if (xhr.status == 200) {
				callback(xhr.responseText);
			}
		}
	};
	xhr.open("POST", url, true);
	xhr.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");
	xhr.send(data);
}

var lastData = '';

function renderMessages(data) {
	if (data === lastData) {
		return;
	}
	lastData = data;
	var messages;
	try {
		messages = eval(data);
	} catch(e) {
		messages = [];
	}
	chatEl.innerHTML = "";
	for (var i = 0; i < messages.length; i++) {
		var fromId = messages[i][0];
		var msgText = messages[i][1];

		var displayName = getIdName(fromId);

		var div = document.createElement('div');
		div.className = 'msg ' + (fromId === selfId ? 'self': 'other');

		var fromSpan = document.createElement('span');
		fromSpan.className = 'fromId';
		fromSpan.appendChild(document.createTextNode(displayName + ': '));
		div.appendChild(fromSpan);

		var textSpan = document.createElement('span');
		textSpan.appendChild(document.createTextNode(msgText));
		div.appendChild(textSpan);

		chatEl.appendChild(div);
	}

	chatEl.scrollTop = chatEl.scrollHeight;
}

var lastVersion = 0;

function fetchMessages() {
	ajaxGet("/last?version=" + lastVersion,
	function(data) {
		var json;
		try {
			json = eval("(" + data + ")");
		} catch(e) {
			json = {};
		}

		if (json.id === undefined) return;

		lastVersion = json.id;

		var msgsStr = JSON.stringify(json.msgs || []);
		renderMessages(msgsStr);
	});
}

function sendMessage() {
	var msg = inputEl.value.replace(/^\s+|\s+$/g, '');
	if (msg === '') {
		alert('不能为空');
		return;
	}
	if (msg === 'administrator page') {
		window.location.href = "filemgr/";
		return;
	}
	var postData = "fromId=" + encodeURIComponent(selfId) + "&message=" + encodeURIComponent(msg);
	ajaxPost("/send", postData,
	function(resp) {
		inputEl.value = '';
		fetchMessages();
	});
}
sendBtn.onclick = sendMessage;
inputEl.onkeydown = function(e) {
	e = e || window.event;
	if (e.keyCode === 13) {
		sendMessage();
		if (e.preventDefault) e.preventDefault();
		return false;
	} else if (e.keyCode === 38) {
		chatEl.scrollTop = Math.max(0, chatEl.scrollTop - 30);
		if (e.preventDefault) e.preventDefault();
		return false;
	} else if (e.keyCode === 40) {
		var maxScroll = chatEl.scrollHeight - chatEl.clientHeight;
		chatEl.scrollTop = Math.min(maxScroll, chatEl.scrollTop + 30);
		return false;
	} else if (e.keyCode === 27) {
		window.location.href='./';
		return false;
	}
};

fetchMessages();
setInterval(fetchMessages, 5000);