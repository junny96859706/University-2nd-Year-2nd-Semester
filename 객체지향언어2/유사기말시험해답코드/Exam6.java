import java.awt.*;
import javax.swing.*;
import javax.swing.event.*;

public class Exam6 extends JFrame {
	private JSlider slider = new JSlider(1,100,50);
	private JLabel label = new JLabel("Love Java");
	
	public Exam6() {
		super("JSlider Practice Frame");
		setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
		Container c = getContentPane();
		c.setLayout(new BorderLayout());		
		c.add(slider, BorderLayout.NORTH);
		c.add(label, BorderLayout.CENTER);		
		
		// 슬라이더의 속성 설정
		slider.setMajorTickSpacing(20);
		slider.setMinorTickSpacing(5);
		slider.setPaintLabels(true);
		slider.setPaintTicks(true);
		
		label.setHorizontalAlignment(JLabel.CENTER);
		label.setOpaque(true);
		label.setFont(new Font("TimesRoman", Font.PLAIN, slider.getValue()));		

		slider.addChangeListener(new ChangeListener() {
			// 본인이 작성하라 시작
			@Override
			public void stateChanged(ChangeEvent e) {
				JSlider s = (JSlider)e.getSource();
				label.setFont(new Font("TimesRoman", Font.PLAIN, s.getValue()));
			}
			// 본인이 작성하라 종료
			
		});

		setSize(400,250);
		setVisible(true);
	}
	public static void main(String[] args) {
		new Exam6();
	}
}
