#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <GalaxyIncludes.h>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    //用户继承采集事件处理类


public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    MainWindow	*m_pBitmap;     //图像操作类



// 信号槽函数
private slots:
    void on_open_camera_clicked();

    void on_close_camera_clicked();

    void on_start_acquisition_clicked();

    void on_stop_acquisition_clicked();

private:
    Ui::MainWindow *ui;
    bool               m_bIsColor;                       //是否支持彩色相机
    int64_t            m_nImageHeight;                   //原始图像高
    int64_t            m_nImageWidth;                    //原始图像宽
    BITMAPINFO         *m_pBmpInfo;	                     //BITMAPINFO 结构指针，显示图像时使用
    char               m_chBmpBuf[2048];	             //BIMTAPINFO 存储缓冲区，m_pBmpInfo即指向此缓冲区
    uchar              *m_pImageBuffer;                  //保存翻转后的图像用于显示

    bool		m_bIsOpen;				//打开设备标识
    bool		m_bIsSnap;				//采集图像标识
    //大恒相机API
    CGXFeatureControlPointer			*m_pFeatureEventHandler;				//远端设备事件回调对象
    CGXDevicePointer					m_ObjDevicePtr;							//设备句柄
    CGXStreamPointer					m_ObjStreamPtr;							//设备流
    CGXFeatureControlPointer			m_ObjFeatureControlPtr;					//属性控制器
    CGXFeatureControlPointer			m_ObjStreamFeatureControlPtr;			//流层控制器



private:
    MainWindow& operator=(const MainWindow&);
    MainWindow(const MainWindow&);
    void UpdateUI();
    //判断PixelFormat是否为8位
    bool __IsPixelFormat8(GX_PIXEL_FORMAT_ENTRY emPixelFormatEntry);

    //为彩色相机图像显示准备资源
    void __ColorPrepareForShowImg();

    //判断是否兼容
    bool __IsCompatible(BITMAPINFO *pBmpInfo, uint64_t nWidth, uint64_t nHeight);

    //更新Bitmap的信息
    void __UpdateBitmap(CImageDataPointer& objCImageDataPointer);

    //将m_pBufferRGB中图像显示到界面
    void __DrawImg(uchar* pBuffer);

    //计算宽度所占的字节数
    int64_t __GetStride(int64_t nWidth, bool bIsColor);



};
#endif // MAINWINDOW_H
