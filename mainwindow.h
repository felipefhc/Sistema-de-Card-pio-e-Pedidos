#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QSpinBox>
#include <QLabel>
#include <QList>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onTabWidgetTabCloseRequested(int index);

private:
    struct Item {
        QSpinBox *spin;
        QLabel   *total;
        int       preco;
    };
    struct Categoria {
        QString     nome;
        QLabel     *labelTotal;
        QList<Item> itens;
    };
    QList<Categoria> categorias;

    void atualizarTotais();
    Ui::MainWindow *ui;

    int totalGeral = 0;
    void atualizarBotaoFinalizar();
    void cancelarPedido();
    void finalizarPedido();
};
#endif // MAINWINDOW_H