// 由 C++ 经 WebChannel 推送的全局数据
var drones = [];

var tasks = [];

var statusText = { done: "已完成", partial: "部分完成", doing: "进行中" };

function renderDroneList() {
    var box = document.getElementById("droneList");
    box.innerHTML = "";

    drones.forEach(function (d) {
        var item = document.createElement("div");
        item.className = "list-item";
        item.innerHTML =
          '<div class="row1">' +
            '<span class="name">' + d.name + '（' + d.id + '）</span>' +
            '<span class="status-dot ' + (d.online ? "status-online" : "status-offline") + '">' +
              (d.online ? "在线" : "离线") + '</span>' +
          '</div>' +
          '<div class="meta">电量：' + d.battery + '%　位置：' + d.location + '</div>';
        box.appendChild(item);
    });

    document.getElementById("droneCount").innerText = drones.length + " 架";

    var sel = document.getElementById("filterDrone");
    sel.innerHTML = '<option value="">请选择无人机</option>';
    drones.forEach(function (d) {
        var opt = document.createElement("option");
        opt.value = d.name;
        opt.innerText = d.name;
        sel.appendChild(opt);
    });
}

function renderTaskList(list) {
    var box = document.getElementById("taskList");
    box.innerHTML = "";

    if (!list.length) {
        var empty = document.createElement("div");
        empty.style.cssText = "padding: 36px 10px;text-align:center;color:rgba(190,232,247,.65);font-size:13px;";
        empty.innerText = "暂无符合条件的任务";
        box.appendChild(empty);
        return;
    }

    list.forEach(function (t) {
        var item = document.createElement("div");
        item.className = "task-item";
        item.innerHTML =
          '<div class="task-title">' + t.target + '</div>' +
          '<div class="task-status ' + t.status + '">' + statusText[t.status] + '</div>' +
          '<div class="task-meta">' +
            '<strong>无人机：</strong>' + t.drone + '<br>' +
            '<strong>时间安排：</strong>' + t.time +
          '</div>';
        box.appendChild(item);
    });
}

document.getElementById("btnSearch").addEventListener("click", function () {
    var target = document.getElementById("filterTarget").value;
    var drone = document.getElementById("filterDrone").value;
    var name = document.getElementById("filterTaskName").value.trim();
    var start = document.getElementById("filterStart").value;
    var end = document.getElementById("filterEnd").value;

    var filtered = tasks.filter(function (t) {
        if (target && t.target.indexOf(target) === -1) return false;
        if (drone && t.drone !== drone) return false;
        if (name && t.target.indexOf(name) === -1) return false;
        if (start && t.time < start) return false;
        if (end && t.time > end + " 23:59:59") return false;
        return true;
    });

    renderTaskList(filtered);
});

// 底部导航仅切换选中样式；后续可在这里接入各页面路由
document.querySelectorAll(".nav-item").forEach(function (nav) {
    nav.addEventListener("click", function () {
    document.querySelectorAll(".nav-item").forEach(function (item) {
      item.classList.remove("active");
    });
    nav.classList.add("active");
    });
});

// ===================== 地图初始化 =====================
var map = null;
var markers = [];

function initMap() {
    map = new BMapGL.Map("container");
    var center = new BMapGL.Point(104.065735, 30.659462);
    map.centerAndZoom(center, 15);
    map.enableScrollWheelZoom(true);
    map.addControl(new BMapGL.ScaleControl());

    //设置地图样式
    map.setMapStyle({
        styleId: "8c947fbe30b9c0ffc6543a1e9eb8adfb"
    });

    drones.forEach(function (d) {
        addDroneMarker(d.lng, d.lat, d.name);
    });
}

function addDroneMarker(lng, lat, name) {
    if (!map) return;

    var point = new BMapGL.Point(lng, lat);
    var marker = new BMapGL.Marker(point);
    map.addOverlay(marker);
    markers.push(marker);

    var infoWindow = new BMapGL.InfoWindow(name || "无人机", {
        width: 200,
        height: 80
    });

    marker.addEventListener("click", function () {
        map.openInfoWindow(infoWindow, point);
    });
}

function addMarker(lng, lat) {
    addDroneMarker(lng, lat, "外部设备");
}

// 通用数据加载：通过 Q_INVOKABLE 方法名获取数组
function loadArray(channelObject, methodName) {
    return channelObject[methodName]().then(function (data) {
        return Array.isArray(data) ? data : [];
    });
}

// 刷新无人机列表
function refreshUavList(totalData) {
    return loadArray(totalData, "getUavList").then(function (data) {
        drones = data;
        renderDroneList();
    });
}

// 刷新任务列表
function refreshTaskList(totalData) {
    return loadArray(totalData, "getTaskList").then(function (data) {
        tasks = data;
        renderTaskList(tasks);
    });
}

// 数据配置：后续新增数据只在这里添加
var dataLoaders = [
    {
        signal: "uavListChanged",
        refresh: refreshUavList
    },
    {
        signal: "taskListChanged",
        refresh: refreshTaskList
    }
];

//绑定信号
function bindDataSignals(totalData) {
    dataLoaders.forEach(function (item) {
        totalData[item.signal].connect(function () {
            item.refresh(totalData);
        });
    });
}

//异步加载初始化数据
function loadInitialData(totalData) {
    return Promise.all(
        dataLoaders.map(function (item) {
            return item.refresh(totalData);
        })
    );
}

// ===================== Qt <-> JS 通道注册 =====================
// getUavList() 是 Q_INVOKABLE 的异步 RPC 方法,
// 调用后返回的不是数据本身，而是一个 Promise
//（QWebChannel 调用会返回 Promise，数据要在 .then 里拿）。
function initWebChannel() {
    if (typeof QWebChannel === "undefined") return;

    new QWebChannel(qt.webChannelTransport, function (channel) {
        const totalData = channel.objects.JSInterface;

        bindDataSignals(totalData);

        loadInitialData(totalData).catch(function (err) {
            console.error("获取初始数据失败：", err);
        });
    });
}


// ===================== 启动 =====================

if (typeof BMapGL === "undefined") {
    document.getElementById("container").innerHTML =
    '<div class="map-fallback">百度地图脚本加载失败：请检查网络连接或地图 AK 是否有效</div>';
} else {
    initMap();
}

initWebChannel();