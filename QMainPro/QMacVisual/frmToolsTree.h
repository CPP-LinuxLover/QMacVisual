//工具箱
#pragma once
#pragma execution_character_set("utf-8")

#include <QtWidgets/QWidget>
#include "ui_frmToolsTree.h"
#include <QGridLayout>
#include "qttreewidget.h"
#include "maininterface.h"

typedef std::pair<QString, std::list<QString> > ToolsPair;

class frmToolsTree : public QWidget
{
    Q_OBJECT

public:
    frmToolsTree(QWidget* parent = Q_NULLPTR);

private:
    Ui::frmToolsTreeClass ui;

private:   
    void ToolsTreeWidgetInit();
    QString GetIconName(QString Name);
    QPixmap GetIcon(QString fileName);

private:
    QtTreeWidget* mToolTreeWidget;  
    std::vector<ToolsPair> mToolNamesVec;       //保存工具箱中的模块信息和模块中的工具列表<modelname, toollist>
    std::list<QString> mToolNameList;           //这是一个临时变量

private:
    int LoadPlugins(QString str);
    void PopulateTree(QString str, QObject* pluginInterface, MainInterface* i);
};
