import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

public class Exam5 extends JFrame {
	public Exam5() {
		super("마우스 휠을 굴려 폰트 크기 조절");
		setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
		Container c = getContentPane();
		c.setLayout(new FlowLayout());
		
		JLabel label = new JLabel("Love Java");
		c.add(label);
		
		label.setFont(new Font("Arial", Font.PLAIN, 15)); // 15 픽셀 크기
		
		label.addMouseWheelListener(new MouseWheelListener() {
			// 본인이 작성하라
			
		});

		setSize(300,150);
		setVisible(true);
	}
	
	static public void main(String [] args) {
		new Exam5();
	}
}
