#include "frmToolsTree.h"
#include <QHeaderView>
#include <QStyleFactory>
#include <QDir>
#include <QPluginLoader>
#include "GlobalVariable.h"
#include <qdebug.h>
#include <QMessageBox>

//QString ThemeColor = "#20B2AA";		//好像不起作用， 先屏蔽
//QString ThemeColor = "#ffffff";

frmToolsTree::frmToolsTree(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	setWindowFlags(Qt::FramelessWindowHint);
	ToolsTreeWidgetInit();		//初始化工具列表
}

//工具列表初始化
void frmToolsTree::ToolsTreeWidgetInit()
{
	mToolTreeWidget = new QtTreeWidget(this);
	QGridLayout* ToolGLayout = new QGridLayout(ui.ToolTreeFrame);	//新建表格布局
	ToolGLayout->setContentsMargins(0, 0, 0, 0);			//类似设置显示客户区， 
	ToolGLayout->setSpacing(5);							//设置网格中单元格间隔，感觉修改后没有变化
	ToolGLayout->addWidget(mToolTreeWidget, 0, 0);		//为表格布局增加一个treewidget
	mToolTreeWidget->setIconSize(QSize(24, 24));		//设置图标尺寸
	//显示虚线
	mToolTreeWidget->setStyle(QStyleFactory::create("windows"));

	//更换系统默认图标
	mToolTreeWidget->setStyleSheet("QTreeWidget::branch:has-children:!has-siblings:closed,\
	QWidget{border: 1px;border-style: solid;border-color: #d9d9d9}\
	QTreeWidget::item{color: #363636}\
	QTreeWidget::item{height: 30px}\
    QTreeView::item::selected{background-color:#96B5A8}\
	QTreeWidget::branch:closed:has-children:!has-siblings{border-style: none; border-image: none; image: url(:/res/ico/unfold.png);}\
	QTreeWidget::branch:closed:has-children:has-siblings{border-image: none; image: url(:/res/ico/unfold.png);}\
	QTreeWidget::branch:open:has-children:!has-siblings{border-image: none; image: url(:/res/ico/fold.png);}\
	QTreeWidget::branch:open:has-children:has-siblings{border-image: none; image: url(:/res/ico/fold.png);}"
	"QScrollBar:vertical{" //设置滚动条样式
	"background:#FFFFF2;"  //背景色  
	"padding-top:20px;"    //上预留位置(放置向上箭头）  
	"padding-bottom:20px;" //下预留位置(放置向下箭头）  
	"padding-left:2px;"    //左预留位置 
	"padding-right:2px;"   //右预留位置 
	"border-left:1px solid #d7d7d7;}" //左分割线  
	"QScrollBar::handle:vertical{" //滑块样式  
	"background:#dbdbdb;"  //滑块颜色  
	"border-radius:6px;"   //边角圆
	"min-height:20px;}"    //滑块最小高度
	"QScrollBar::handle:vertical:hover{" //鼠标触及滑块样式  
	"background:#d0d0d0;}" //滑块颜色  
	"QScrollBar::add-line:vertical{" //向下箭头样式  
	"background:url(:/res/ico/down.png) center no-repeat;}"
	"QScrollBar::sub-line:vertical{" //向上箭头样式
	"background:url(:/res/ico/up.png) center no-repeat;}");
	//设置字体及字体大小
	QFont font("微软雅黑 Light");
	font.setPixelSize(16.5);			//设置字体高度
	mToolTreeWidget->setFont(font);		//应用字体
	mToolTreeWidget->header()->setVisible(false);		//不显示列表头
	mToolTreeWidget->clear();							//清除树控件的内容
	this->setAcceptDrops(false);						//不允许拖放操作

														//工具列表
	ToolsPair toolPair;		//成对数据 std::pair<QString, std::list<QString> >，第一个数据是项目名称，第二个数据是项目列表									
	//加入“图像处理”项目
	LoadPlugins("图像处理");  //加载图像处理	
	toolPair.first = "图像处理";
	toolPair.second = mToolNameList;		//LoadPlugins函数会填充firstname为“图像处理”的插件到mToolNameList中
	mToolNamesVec.push_back(toolPair);		//将firstname 和 secondname构成的成对数据加入mToolNamesVec成员变量
	mToolNameList.clear();

	//检测识别
	LoadPlugins("检测识别");		//加载检测识别		
	toolPair.first = "检测识别";	//-->这里是工具树显示出的名称
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//标定工具
	LoadPlugins("标定工具");  //加载标定工具	
	toolPair.first = "标定工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//对位工具
	LoadPlugins("对位工具");  //加载对位工具		
	toolPair.first = "对位工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//几何工具
	LoadPlugins("几何工具");  //加载几何工具
	toolPair.first = "几何工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//几何测量
	LoadPlugins("几何测量");  //加载几何测量	
	toolPair.first = "几何测量";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//三维检测	
	LoadPlugins("三维检测");  //加载三维检测
	toolPair.first = "三维检测";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//逻辑工具
	LoadPlugins("逻辑工具");  //加载逻辑工具	
	toolPair.first = "逻辑工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//通讯工具
	LoadPlugins("通讯工具");  //加载通讯工具	
	toolPair.first = "通讯工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//系统工具
	LoadPlugins("系统工具");  //加载系统工具	
	toolPair.first = "系统工具";
	toolPair.second = mToolNameList;
	mToolNamesVec.push_back(toolPair);
	mToolNameList.clear();
	//循环处理图标	
	for (int i = 0; i < mToolNamesVec.size(); i++)
	{
		QString toolBoxName = mToolNamesVec[i].first;			//得到模块名称
		QStringList toolList(mToolNamesVec[i].second.begin(), mToolNamesVec[i].second.end());	//得到模块中的工具列表
		QTreeWidgetItem* itemParent = new QTreeWidgetItem(mToolTreeWidget);	//模块节点
		itemParent->setText(0, toolBoxName);
		itemParent->setIcon(0, QIcon(":/res/ico/tool.ico"));
		itemParent->setFlags(Qt::NoItemFlags | Qt::ItemIsEnabled);
		for (int j = 0; j < toolList.count(); j++)	//工具节点
		{
			QTreeWidgetItem* treeItem = new QTreeWidgetItem(itemParent, QStringList(toolList[j]));
			QPixmap pixmap = GetIcon(GetIconName(toolList[j]));	//工具名称即为图片名称
			treeItem->setIcon(0, pixmap);		//通过图标名称设置图标
		}
	}
}

/*
 * @function PluginsApp::LoadPlugins 加载插件、插件放在Plugins文件夹下
 * @return 返回插件的个数
 */
int frmToolsTree::LoadPlugins(QString str)
{
	int count = 0;
	QString AppPath = qApp->applicationDirPath();		//得到应用程序工作目录
	QDir pluginsDir( AppPath );
	if (!pluginsDir.cd("Plugins")) return -1;			//进入下一级地址"Plusins\"
	QStringList filters;
	filters << "*.dll"/*<<"*.lib"*/;		//可以多种格式或者单个格式
	//filters << "*.lib";				//过滤条件
	pluginsDir.setFilter(QDir::Files | QDir::NoSymLinks);	//设置类型过滤器，只为文件格式
	pluginsDir.setNameFilters(filters);						//设置文件名称过滤器
	foreach(QString fileName, pluginsDir.entryList())		//遍历出所有通过过滤器的文件的文件名
	{//这个循环已经加载了所有插件， 这里应该是有问题的， 
		QString absPath = pluginsDir.absoluteFilePath(fileName);		//根据文件名的绝对路径
		QPluginLoader pluginLoader( absPath );				//QPluginLoader会去比对生成插件时的库版本，如果版本不对，则不会加载
		QObject* plugin = pluginLoader.instance();			//尝试加载插件， 成功返回一个QObject指针
		if (plugin)
		{
			auto treeInterface = qobject_cast<MainInterface*>(plugin);		//转换为实际的插件对象指针
			if (treeInterface)
			{
				++count;
				//加载插件后生成Tree
				PopulateTree(str, plugin, treeInterface);
			}
		}
		else
		{
			QString qerror = pluginLoader.errorString();
			//QMessageBox::information(this, "warrin", qerror);
		}
	}
	return count;
}

/*
 * @function PluginsApp::PopulateTree 根据插件生成Tree
 * @param pluginInterface 插件
 * @param i 插件实现的接口
 */
void frmToolsTree::PopulateTree(QString str, QObject* pluginInterface, MainInterface* i)
{
	try
	{
		if (i->information() == str)
		{
			mToolNameList.push_back(i->name());
		}
	}
	catch(...){}
}

// 获取图标
QPixmap frmToolsTree::GetIcon(QString fileName)
{
	return IconHelper::Instance()->getPixmap(fileName);
}

// 获取图标路径
QString frmToolsTree::GetIconName(QString Name)
{
	QString IconName;
	if (Name.contains("获取图像")) IconName = ":/res/ico/image_source.png";
	if (Name.contains("图像显示")) IconName = ":/res/ico/image_view.ico";
	if (Name.contains("导出图像")) IconName = ":/res/ico/export_image.png";	
	if (Name.contains("预处理")) IconName = ":/res/ico/morphology.png";
	if (Name.contains("图像拼接")) IconName = ":/res/ico/image_splice.png";	
	if (Name.contains("图像修复")) IconName = ":/res/ico/repair.png";	
	if (Name.contains("图像细化")) IconName = ":/res/ico/skeleton.png";
	if (Name.contains("图像翻转")) IconName = ":/res/ico/flip.png";
	if (Name.contains("图像旋转")) IconName = ":/res/ico/rotate.png";
	if (Name.contains("透视变换")) IconName = ":/res/ico/perspective.png";	
	if (Name.contains("裁切图像")) IconName = ":/res/ico/crop.png";
	if (Name.contains("创建ROI")) IconName = ":/res/ico/roi.png";
	if (Name.contains("条形码识别")) IconName = ":/res/ico/barcode.png";
	if (Name.contains("斑点分析")) IconName = ":/res/ico/blob.png";
	if (Name.contains("二维码识别")) IconName = ":/res/ico/qrcode.png";
	if (Name.contains("字符识别")) IconName = ":/res/ico/ocr.png";
	if (Name.contains("分类器")) IconName = ":/res/ico/classifier.png";
	if (Name.contains("颜色识别")) IconName = ":/res/ico/color_r.png";	
	if (Name.contains("亮度检测")) IconName = ":/res/ico/brightness.png";
	if (Name.contains("图像清晰度")) IconName = ":/res/ico/clarity.png";		
	if (Name.contains("轮廓特征选择")) IconName = ":/res/ico/shape.png";
	if (Name.contains("N点标定")) IconName = ":/res/ico/ert_calib.png";
	if (Name.contains("畸变标定")) IconName = ":/res/ico/distortion_calib.png";
	if (Name.contains("测量标定")) IconName = ":/res/ico/measure_calib.png";
	if (Name.contains("灰度匹配")) IconName = ":/res/ico/match.png";	
	if (Name.contains("形状匹配")) IconName = ":/res/ico/shape_match.png";
	if (Name.contains("目标跟踪")) IconName = ":/res/ico/track.png";
	if (Name.contains("线性计算")) IconName = ":/res/ico/affine.png";
	if (Name.contains("寻找圆")) IconName = ":/res/ico/find_circle.png";
	if (Name.contains("寻找直线")) IconName = ":/res/ico/find_line.png";
	if (Name.contains("拟合圆")) IconName = ":/res/ico/fit_circle.png";
	if (Name.contains("拟合椭圆")) IconName = ":/res/ico/fit_ellipse.png";
	if (Name.contains("拟合直线")) IconName = ":/res/ico/fit_line.png";
	if (Name.contains("获取边界点")) IconName = ":/res/ico/border_point.png";
	if (Name.contains("线圆交点")) IconName = ":/res/ico/line_circle.png";
	if (Name.contains("点+点")) IconName = ":/res/ico/point_point.png";
	if (Name.contains("点+线")) IconName = ":/res/ico/point_l.png";
	if (Name.contains("线线交点")) IconName = ":/res/ico/intersection.png";
	if (Name.contains("查找圆缺角")) IconName = ":/res/ico/rounded_c.png";	
	if (Name.contains("边缘宽度测量")) IconName = ":/res/ico/edge.png";
	if (Name.contains("拟合平面")) IconName = ":/res/ico/flatness.png";	
	if (Name.contains("扩展库")) IconName = ":/res/ico/extension_library.png";
	if (Name.contains("跳转语句")) IconName = ":/res/ico/goto.png";
	if (Name.contains("判断语句")) IconName = ":/res/ico/logic_judge.png";
	if (Name.contains("结束语句")) IconName = ":/res/ico/end.png";
	if (Name.contains("脚本编辑")) IconName = ":/res/ico/script_edit.png";
	if (Name.contains("TCP/IP服务器")) IconName = ":/res/ico/server.png";	
	if (Name.contains("TCP/IP客户端")) IconName = ":/res/ico/client.png";
	if (Name.contains("PLC通信")) IconName = ":/res/ico/plc_communicate.png";
	if (Name.contains("串口通信")) IconName = ":/res/ico/serial_port.png";
	if (Name.contains("通用I/O")) IconName = ":/res/ico/general_io.png";
	if (Name.contains("延时")) IconName = ":/res/ico/delay.png";	
	if (Name.contains("导出CSV")) IconName = ":/res/ico/export_csv.png";
	return IconName;
}
