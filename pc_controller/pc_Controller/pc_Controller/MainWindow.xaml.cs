using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;

namespace pc_Controller
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        int[] mouse_pos = new int[2];
        public MainWindow()
        {
            InitializeComponent();
        }
        private void mousemove(object sender, MouseEventArgs m)
        {
            Point pos = m.GetPosition((IInputElement)sender);//
            double x = pos.X, y = pos.Y;
            x = Math.Round(x, 1, MidpointRounding.AwayFromZero);//少数第2位を四捨五入
            y = Math.Round(y, 1, MidpointRounding.AwayFromZero);
            kani.Text = "x=" + x + " y=" + y;
            MoveObject(x, y);
        }
        private void MoveObject(double _x, double _y)
        {
            Canvas.SetLeft(ebi, _x);
            Canvas.SetTop(ebi, _y);
        }//つくった四角を動かす
    }
}