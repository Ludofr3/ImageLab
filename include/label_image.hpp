#include <QPixmap>
#include <QLabel>
#include <QResizeEvent>

class LabelImage: public QLabel
{
private:
  QString fileName;
  QPixmap _qPixmap, _qPixmapScaled;

public:
  explicit LabelImage(QString _fileName);
  ~LabelImage();
  void setPixmap(const QPixmap &qPixmap) { setPixmap(qPixmap, size()); }

protected:
  virtual void resizeEvent(QResizeEvent *QEvent);

private:
  void setPixmap(const QPixmap &qPixmap, const QSize &size);
};

