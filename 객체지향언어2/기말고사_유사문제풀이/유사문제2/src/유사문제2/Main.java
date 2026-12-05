package 유사문제2;

public class Main {

	public static void main(String[] args) {
		int [] array1 = { 1, 5, 7, 9 };
		int [] array2 = { 3, 6, -1, 100, 77 };
		int [] array3 = Exam2.concat(array1, array2);
		
		System.out.println("제출자: 이지형\n");
		Exam2.print(array3);
	}

}
