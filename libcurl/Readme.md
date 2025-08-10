libcurl 정리. -> 인스턴스 당 한번의 http 요청을 한다는 가정.
1. "전역" 초기화 필요. curl_global_init(CURL_GLOBAL_ALL); -> 프로그램 동작 시 한 번만 필요. 예시) main() 처음에.
2. 인스턴스 마다의 Curl* 핸들러 생성. Curl* curl = curl_easy_init(); -> http 요청에 필요한 정보를 curl에 삽입.
3. 핸들러(curl)에 http 요청에 필요한 정보 삽입. curl_easy_setopt(핸들러 변수명, 옵션, 옵션의 값) -> url/header/body/response
3-1. curl_easy_setopt(curl, CURLOPT_URL, "http://demo.lampad.co.kr") -> url 설정
3-2. curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers); -> header 설정 
    (curl_slist* headers = nullptr; headers = curl_slist_append(headers, "Content-Type: application/json");)
3-3. curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str()); -> body 설정
     curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, body.size()); -> body 길이
3-4. std::ofstream out("out.bin", std::ios::binary); 
     curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeToFile); -> response를 파일로 저장
     curl_easy_setopt(curl, CURLOPT_WRITEDATA, &out);
4. http 요청 실행. curl_easy_perform(curl);
5. http 요청 뒤에 핸들러의 헤더 해제. curl_slist_free_all(headers);
6. curl 핸들 해제. curl_easy_cleanup(curl);
7. "전역" 정리 필요. curl_global_cleanup(); -> 프로그램 끝날 시 한 번만 필요. 예시) main() 끝에.