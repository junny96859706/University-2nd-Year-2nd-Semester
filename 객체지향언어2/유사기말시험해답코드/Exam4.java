import java.io.*;

public class Exam4 {

	public static void main(String[] args) {		
		try {
			File f = new File("doc/a.txt");
			// 본인이 작성하라 시작
			FileReader fin = new FileReader(f);
			int c;
			while((c=fin.read()) != -1) {
				char a = (char)c;
				if(Character.isLowerCase(a))
					a = Character.toUpperCase(a);
				System.out.print((char)a);
			}
			fin.close();
			// 본인이 작성하라 종료
			
		}
		catch(IOException e) {
			System.out.println("파일 읽기 오류");
		}

	}

}
