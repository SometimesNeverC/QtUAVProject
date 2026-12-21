// 示例数据(后续可由 C++ 经 WebChannel 推送)
var drones = [

];

var tasks = [
  { target: "110kV 成华线变电站", drone: "巡检一号", time: "2025-1-1 00:00:00", status: "partial" },
  { target: "输电线路走廊巡检",   drone: "巡检二号", time: "2025-2-7 01:01",   status: "done" },
  { target: "园区厂房外观巡检",   drone: "巡检三号", time: "2025-3-10 02:02",  status: "partial" },
  { target: "油气管道沿线巡查",   drone: "巡检四号", time: "2025-4-4 03:03",   status: "done" },
  { target: "变电站设备精细化巡检", drone: "巡检一号", time: "2025-5-5 04:04",  status: "partial" },
  { target: "输电线路通道树障排查", drone: "巡检二号", time: "2025-6-6 05:05",  status: "done" }
];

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

// ===================== Qt <-> JS 通道注册 =====================
function initWebChannel() {
    if (typeof QWebChannel === "undefined") return;
    new QWebChannel(qt.webChannelTransport, function (channel) {
        const uavData = channel.objects.JSInterface;
        uavData.uavListChanged.connect(function(){
            drones = uavData.getUavList();
        })
        drones = uavData.getUavList();
        console.log(drones);
    });
}

// ===================== 启动 =====================
renderDroneList();
renderTaskList(tasks);

if (typeof BMapGL === "undefined") {
    document.getElementById("container").innerHTML =
    '<div class="map-fallback">百度地图脚本加载失败：请检查网络连接或地图 AK 是否有效</div>';
} else {
    initMap();
}

initWebChannel();