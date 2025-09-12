# 한글 BASIC 인터프리터

한글로 만든 BASIC 인터프리터입니다. 초기 Apple BASIC을 한글화한 것입니다.

## 빌드 및 테스트 방법
g++와 make를 실행할 수 있는 환경에서 다음 명령어를 수행합니다.
``` shell
$ make
```

제대로 실행되는지 확인하려면 다음 명령어를 수행합니다.
``` shell
$ make test
```
정상적으로 설치된 후에는 다음과 같은 결과가 나와야 합니다.
```
---------
  안녕,
코베이직?
---------
```

## 실행 방법(대화형)
실행 파일 kobasic을 다음과 같이 실행합니다. 
UTF-8 인코딩을 사용하므로 
Windows 사용자는 먼저 `gokob`를 실행하면 편리합니다([Windows용 배치 파일] 섹션 참고).
``` shell
$ ./kobasic
출력 1 + 2
3
출력 "안녕?"
안녕?
10 출력 "안녕? ";
20 출력 "코베이직!"
목록
10 출력 "안녕? ";
20 출력 "코베이직!"
실행
안녕? 코베이직!
10 출력 "안녕?"
목록
10 출력 "안녕?"
20 출력 "코베이직!"
실행
안녕?
코베이직!
끝
```

## 실행 방법(소스코드 실행)
UTF-8 인코딩으로 작성된 소스코드(예: `code.kob`)가 있다면 다음과 같이 실행할 수 있습니다.
``` shell
$ ./kobasic code.kob
```
소스코드의 예는 hello.kob를 참고하세요.


## 코베이직(KoBASIC) 키워드
코베이직은 Apple BASIC을 바탕으로 만든 것입니다.
Apple BASIC 대비 코베이직 키워드를 정리하면 다음과 같습니다.
```
PRINT      출력
INPUT      입력
GOTO       분기
IF         조건
THEN       참이면
FOR        반복
TO         ..
STEP       폭
NEXT       다음
END        끝
REM        주석
GOSUB      순회
RETURN     복귀
DIM        배열
DATA       자료
READ       읽기
RESTORE    첫자료
```

## Windows용 배치 파일
K-Prolog 프로그램 파일은 UTF-8 인코딩으로 작성해야 합니다.
이를 Windows의 명령 프롬프트(`cmd`) 창에서 보려면 문자 인코딩을 UTF-8 인코딩(코드페이지 65001)으로 바꾸어야 합니다.
이때 `WinCmds` 폴더의 다음 명령어를 사용할 수 있습니다.
```
gokob
```
다시 원래 인코딩(코드페이지 949, EUC-KR 호환)으로 명령 프롬프트를 회복하려면, 같은 폴더의 다음 명령어를 사용하기 바랍니다.
```
bokog
```


## 개발 과정

1. Grammar 정리(`KoBASIC_Grammar.txt`): EBNF 형식으로 문법을 정리함

2. 어휘 분석기 개발: 정수, 문자열, 기호를 인식하는 어휘 분석기 개발

3. 순환 하강 구문분석기(recursive descent parser) 1차 개발: 수식 이하의 순환 하강 구문 분석기 개발

4. 어휘 분석기 수정: 대소문자 구별하지 않도록 수정

5. 속성 설정(타입 AttrVal): 정수(ival)와 문자열(sval)의 공용체로 속성 타입 개발 후 어휘 분석기(전역 변수 가정)와 구문 분석기 수정

6. 속성 확장(타입 Node): 트리를 속성으로 포함할 수 있도록 포인터(pval) 속성 추가

7. 구문 트리 구성 1차 개발: 수식 이하의 트리 구성

8. 구문 트리 구성 2차 개발: 프로그램 전체의 트리 구성

9. 소스 파일 처리: 파일로부터 입력을 받을 수 있도록 수정


## Authors
 * 이석원, iseogwon45@gmail.com, [Seokwon Lee](https://velog.io/@clfdka52/posts)
 * 우균, woogyun@pnu.edu, [Gyun Woo](https://github.com/woogyun)

