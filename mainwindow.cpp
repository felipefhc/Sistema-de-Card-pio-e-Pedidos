#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QRadioButton>
#include <QPushButton>
#include <utility>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    categorias = {
        { "lanches", ui->TotalEmLanches, {
                                            { ui->spinXTudo,   ui->lblTotalXTudo,   30 },
                                            { ui->spinXSalada, ui->lblTotalXSalada, 25 },
                                            { ui->spinXBacon,  ui->lblTotalXBacon,  25 },
                                            { ui->spinXFrango, ui->lblTotalXFrango, 23 },
                                            { ui->spinXVeg,    ui->lblTotalXVeg,    20 },
                                            }},
        { "bebidas", ui->TotalEmBebidas, {
                                            { ui->spinRefrigerante, ui->lblTotalRefrigerante, 10 },
                                            { ui->spinSucos, ui->lblTotalSucos,  8 },
                                            { ui->spinAgua,  ui->lblTotalAgua,  5 },
                                            { ui->spinCerveja, ui->lblTotalCerveja, 12 },
                                            }},
        { "sobremesa", ui->TotalEmSobremesa, {
                                                { ui->spinPudim, ui->lblTotalPudim, 15 },
                                                { ui->spinPave, ui->lblTotalPave, 12 },
                                                { ui->spinBolo, ui->lblTotalBolo, 10 },
                                                }},
        };

    for (const Categoria &cat : std::as_const(categorias)) {
        for (const Item &it : std::as_const(cat.itens)) {
            connect(it.spin, qOverload<int>(&QSpinBox::valueChanged),
                    this, &MainWindow::atualizarTotais);
        }
    }

    for (QRadioButton *rb : { ui->radioPix, ui->radioCartao, ui->radioNota }) {
        connect(rb, &QRadioButton::toggled,
                this, &MainWindow::atualizarBotaoFinalizar);
    }

    connect(ui->btnCancelar, &QPushButton::clicked,
            this, &MainWindow::cancelarPedido);

    connect(ui->btnFinalizar, &QPushButton::clicked,
            this, &MainWindow::finalizarPedido);

    atualizarTotais();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onTabWidgetTabCloseRequested(int index)
{

}

void MainWindow::atualizarTotais()
{
    totalGeral = 0;

    for (const Categoria &cat : std::as_const(categorias)) {
        int soma = 0;

        for (const Item &it : std::as_const(cat.itens)) {
            int subtotal = it.spin->value() * it.preco;
            it.total->setNum(subtotal);
            soma += subtotal;
        }

        cat.labelTotal->setText(QString("Total em %1: R$ %2").arg(cat.nome).arg(soma));
        totalGeral += soma;
    }

    ui->TotalConta->setText(QString("Total da Conta: R$ %1").arg(totalGeral));

    atualizarBotaoFinalizar();
}

void MainWindow::atualizarBotaoFinalizar()
{
    bool temPagamento = ui->radioPix->isChecked()
    || ui->radioCartao->isChecked()
        || ui->radioNota->isChecked();

    ui->btnFinalizar->setEnabled(temPagamento && totalGeral > 0);
}

void MainWindow::cancelarPedido()
{
    for (const Categoria &cat : std::as_const(categorias)) {
        for (const Item &it : std::as_const(cat.itens)) {
            it.spin->setValue(0);
        }
    }

    for (QRadioButton *rb : { ui->radioPix, ui->radioCartao, ui->radioNota }) {
        rb->setAutoExclusive(false);
        rb->setChecked(false);
        rb->setAutoExclusive(true);
    }

    atualizarBotaoFinalizar();
}

void MainWindow::finalizarPedido()
{
    QMessageBox::information(this, "Pedido finalizado",
                             QString("Pedido realizado com sucesso!\nTotal: R$ %1").arg(totalGeral));

    cancelarPedido();
}