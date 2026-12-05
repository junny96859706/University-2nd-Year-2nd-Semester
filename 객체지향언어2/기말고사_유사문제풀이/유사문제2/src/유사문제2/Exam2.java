package 유사문제2;

public class Exam2 {	
	public static int [] concat(int[] a, int[] b) { // 배열 a와 b를 연결한 새로운 배열 리턴
		int tmp [] = new int [a.length + b.length]; // 배열 a와 b를 합한 크기의 배열 생성
		for(int i=0; i<a.length; i++) // 배열 a를 tmp로 복사
			tmp[i] = a[i];

		for(int i=0; i<b.length; i++) { // 배열 b를 tmp로 복사
			int index = a.length + i;
			tmp[index] = b[i];
		}

		return tmp;
	}
	public static void print(int[] a) { // 배열 a 출력
		
		System.out.print("[ ");
		for(int i=0; i<a.length; i++) {
			System.out.print(a[i] + " ");
		}
		System.out.println("]");
	}
}