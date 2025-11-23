var id2name = {
	"FC-0F-E7-98-7E-81": "CZY",
	"FC-0F-E7-98-1D-0F": "ZCB",
	"60-8A-10-BF-7E-4A": "LXY",
	"FC-0F-E7-97-43-CB": "YY",
	"60-8A-10-BD-50-AC": "ZSJ",
	"FC-0F-E7-9A-3A-FF": "WYF",
	"FC-0F-E7-98-37-FC": "QZH",
	"FC-0F-E7-97-52-88": "ZYH",
	"FC-0F-E7-9A-DA-DD": "JFT",
	"FC-0F-E7-98-AC-44": "YHQ",
	"F8-F0-05-64-BA-61": "XZA",
	"FC-0F-E7-98-88-F4": "YPC",
	"FC-0F-E7-97-09-EF": "YYK"
};
function getIdName(id) {
	return id2name[id] || id;
}
function getMacFromName(name) {
    var lowerName = name.toLowerCase();
    for (var mac in id2name) {
        if (id2name.hasOwnProperty(mac)) {
            if (id2name[mac].toLowerCase() === lowerName) {
                return mac;
            }
        }
    }
    return name;
}