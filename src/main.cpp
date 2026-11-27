#include <QApplication>
#include <QWidget>
#include <iostream>
#include <QPushButton>
#include <QVBoxLayout>

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  QWidget window;
  
  window.setFixedSize(320, 240); // TODO: Change later for resize
  window.setWindowTitle(
    QApplication::translate("toplevel", "Image Lab")
  );
  
  QPushButton *button = new QPushButton("Import");
  
  QVBoxLayout *layout = new QVBoxLayout(&window);
  layout->addWidget(button, 0, Qt::AlignCenter);

  window.show();
  return app.exec();
}
