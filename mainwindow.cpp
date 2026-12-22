#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QStringListModel>

// 1. 繼承 QStringListModel，修正拖曳時覆蓋項目的行為
class ReorderableStringListModel : public QStringListModel {
public:
    using QStringListModel::QStringListModel;

    Qt::ItemFlags flags(const QModelIndex &index) const override {
        Qt::ItemFlags defaultFlags = QStringListModel::flags(index);
        if (index.isValid()) {
            // 有效項目允許被拖起，但不允許直接把別項「疊在它身上」
            return (defaultFlags | Qt::ItemIsDragEnabled) & ~Qt::ItemIsDropEnabled;
        }
        // 項目之間的縫隙與空白區域允許放下（Drop）
        return defaultFlags | Qt::ItemIsDropEnabled;
    }

    Qt::DropActions supportedDropActions() const override {
        return Qt::MoveAction;
    }
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ReorderableStringListModel* listModel = new ReorderableStringListModel(
        {"Item 01",
         "Item 02",
         "Item 03",
         "Item 04",
         "Item 05",
         "Item 06",
         "Item 07",
         "Item 08"},
         ui->listView);

    ui->listView->setModel(listModel);

    // 2. 設定 QListView 支援內部拖曳排序
    ui->listView->setDragEnabled(true);                              // 允許拖起項目
    ui->listView->setAcceptDrops(true);                              // 允許放下項目
    ui->listView->setDropIndicatorShown(true);                       // 拖曳時顯示插入位置的橫線提示
    ui->listView->setDragDropMode(QAbstractItemView::InternalMove);  // 限制為列表內部移動（不複製）
    ui->listView->setDefaultDropAction(Qt::MoveAction);              // 預設動作為移動
    ui->listView->setSelectionMode(QAbstractItemView::SingleSelection);

    connect(listModel, &QAbstractItemModel::rowsMoved, listModel, [listModel]() {
        qDebug() << "最新順序:" << listModel->stringList();
    });

    connect(ui->listView, &QListView::clicked, this, [](const QModelIndex &index) {
        qDebug() << "row:" << index.row() << "text:" << index.data().toString();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
