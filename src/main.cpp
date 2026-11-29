#include <QApplication>
#include "main_window.hpp"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  MainWindow window;
  
  //window.setFixedSize(320, 240); // TODO: Change later for resize
  window.setWindowTitle(
    QApplication::translate("toplevel", "Image Lab")
  );
  
  window.show();
  return app.exec();
}
