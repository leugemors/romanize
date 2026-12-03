#ifndef ROMANIZE_NAMES_H
#define ROMANIZE_NAMES_H

/* Conventional spellings and English-oriented succession rules inspired by
 * Melvyn Sopacua's hangul-names and its documented DramaWiki preferences.
 * Surnames: National Institute of Korean Language, surname romanization
 * policy study (2011), including its survey of actual spellings.
 * https://www.korean.go.kr/common/download.do?c_file_name=f9750bb4-86f8-4f92-be3b-ee7810ab0914_0.pdf&file_path=reportData
 *
 * Given-name spellings are editorial defaults, compared with Korean Film
 * Council credits, World Archery rosters and Korea.net usage.
 * https://www.koreanfilm.or.kr/eng/films/index/filmsView.jsp?movieCd=20072152
 * https://www.worldarchery.sport/news/202346/ku-bonchan-returns-koreas-depth-squeezes-out-olympic-champion-lim-sihyeon
 * https://www.korea.net/NewsFocus/policies/view?articleId=215180
 * English word pronunciation examples checked against the Carnegie Mellon
 * Pronouncing Dictionary: https://github.com/cmusphinx/cmudict
 */
static const struct spelling family_names[] = {
    {"강","Kang"}, {"곽","Kwak"}, {"권","Kwon"}, {"김","Kim"},
    {"나","Na"}, {"남","Nam"}, {"남궁","Namgung"}, {"노","Noh"},
    {"류","Ryu"}, {"문","Moon"}, {"민","Min"}, {"박","Park"},
    {"방","Bang"}, {"배","Bae"}, {"백","Baek"}, {"변","Byun"},
    {"서","Seo"}, {"서문","Seomun"}, {"석","Seok"}, {"선우","Sunwoo"},
    {"설","Seol"}, {"성","Sung"}, {"손","Son"}, {"송","Song"},
    {"신","Shin"}, {"심","Shim"}, {"안","Ahn"}, {"양","Yang"},
    {"엄","Um"}, {"오","Oh"}, {"우","Woo"}, {"원","Won"},
    {"유","Yoo"}, {"윤","Yoon"}, {"이","Lee"}, {"임","Lim"},
    {"장","Jang"}, {"전","Jeon"}, {"정","Jung"}, {"제갈","Jegal"},
    {"조","Cho"}, {"주","Joo"}, {"차","Cha"}, {"채","Chae"},
    {"천","Chun"}, {"최","Choi"}, {"추","Choo"}, {"탁","Tak"},
    {"편","Pyun"}, {"표","Pyo"}, {"하","Ha"}, {"한","Han"},
    {"함","Ham"}, {"허","Heo"}, {"현","Hyun"}, {"홍","Hong"},
    {"황","Hwang"}, {"황보","Hwangbo"}, {"독고","Dokgo"},
    {"동방","Dongbang"}, {"사공","Sagong"}, {"소봉","Sobong"},
    {"어금","Eogeum"}, {"망절","Mangjeol"},
    /* Additional last names informed by the NIKL surname spelling survey. */
    {"가","Ka"}, {"간","Kan"}, {"갈","Kal"}, {"감","Kam"},
    {"견","Kyun"}, {"경","Kyung"}, {"계","Kye"}, {"고","Ko"},
    {"공","Kong"}, {"구","Koo"}, {"국","Kook"}, {"궁","Koong"},
    {"궉","Kwok"}, {"근","Keun"}, {"금","Keum"}, {"기","Ki"},
    {"길","Kil"}, {"동","Dong"}, {"맹","Maeng"}, {"명","Myeong"},
    {"목","Mok"}, {"인","In"}, {"필","Pil"},
    {"강전","Kangjeon"}
};

/* Hangul, preferred spelling, approximate English phones (ARPAbet).
 * Some spellings are names or conventional respellings of English words. */
static const struct english_entry {
    const char *hangul;
    const char *spelling;
    const char *phones;
} english_name_dictionary[] = {
    {"강","kang","K AA NG"}, {"규","kyu","K Y UW"},
    {"기","ki","K IY"}, {"나","na","N AA"},
    {"대","dae","D EY"}, {"동","dong","D AO NG"},
    {"루","roo","R UW"}, {"린","rin","R IH N"},
    {"민","min","M IH N"}, {"문","moon","M UW N"},
    {"봄","bom","B OW M"}, {"빈","bin","B IH N"},
    {"서","seo","S AH"}, {"선","sun","S AH N"},
    {"성","sung","S AH NG"}, {"수","soo","S UW"},
    {"순","soon","S UW N"}, {"승","seung","S UH NG"},
    {"시","shi","SH IY"}, {"신","shin","SH IH N"},
    {"아","ah","AA"}, {"애","ae","EH"},
    {"연","yeon","Y AH N"}, {"영","young","Y AH NG"},
    {"오","oh","OW"}, {"온","ohn","OW N"},
    {"용","yong","Y OW NG"}, {"우","woo","W UW"},
    {"운","woon","W UW N"}, {"원","won","W AH N"},
    {"유","yoo","Y UW"}, {"윤","yoon","Y UW N"},
    {"은","eun","UH N"}, {"이","yi","IY"},
    {"인","in","IH N"}, {"일","il","IH L"},
    {"정","jung","JH AH NG"}, {"종","jong","JH AO NG"},
    {"주","joo","JH UW"}, {"준","joon","JH UW N"},
    {"지","ji","JH IY"}, {"진","jin","JH IH N"},
    {"찬","chan","CH AA N"}, {"철","chul","CH AH L"},
    {"태","tae","T EY"}, {"하","ha","HH AA"},
    {"현","hyun","HH Y AH N"}, {"호","ho","HH OW"},
    {"훈","hoon","HH UW N"}, {"희","hee","HH IY"},
    {"건","gun","G AH N"}, {"경","kyung","K Y AH NG"},
    {"계","kye","K Y EH"}, {"광","kwang","K W AA NG"},
    {"근","geun","G UH N"}, {"길","gil","G IH L"},
    {"덕","duck","D AH K"}, {"도","do","D OW"},
    {"두","doo","D UW"}, {"란","ran","R AA N"},
    {"래","rae","R EH"}, {"려","ryuh","R Y AH"},
    {"령","ryung","R Y AH NG"}, {"리","ri","R IY"},
    {"미","mi","M IY"}, {"범","bum","B AH M"},
    {"병","byung","B Y AH NG"}, {"보","bo","B OW"},
    {"본","bon","B OW N"}, {"산","san","S AA N"},
    {"상","sang","S AA NG"}, {"석","seok","S AH K"},
    {"솔","sol","S OW L"}, {"숙","sook","S UW K"},
    {"슬","seul","S UH L"},
    {"안","an","AA N"}, {"열","yeol","Y AH L"},
    {"예","ye","Y EH"}, {"완","wan","W AA N"},
    {"웅","woong","W UW NG"}, {"율","yul","Y UW L"},
    {"재","jae","JH EH"}, {"제","je","JH EH"},
    {"채","chae","CH EH"}, {"청","chung","CH AH NG"},
    {"춘","choon","CH UW N"}, {"해","hae","HH EH"},
    {"혜","hye","HH Y EH"}, {"화","hwa","HH W AA"},
    {"환","hwan","HH W AA N"}, {"혁","hyuk","HH Y AH K"},
    {"효","hyo","HH Y OW"}, {"휘","hwi","HH W IY"},
    {"결","kyul","K Y AH L"}, {"겸","kyum","K Y AH M"},
    {"균","kyun","K Y UW N"}, {"그","geu","G UH"},
    {"남","nam","N AA M"}, {"녀","nyuh","N Y AH"},
    {"다","da","D AA"}, {"단","dan","D AA N"},
    {"달","dal","D AA L"}, {"담","dam","D AA M"},
    {"림","rim","R IH M"},
    {"만","man","M AA N"}, {"매","mae","M EH"},
    {"묵","mook","M UW K"}, {"반","ban","B AA N"},
    {"복","bok","B OW K"}, {"봉","bong","B AO NG"},
    {"부","boo","B UW"}, {"빛","bit","B IH T"},
    {"새","sae","S EH"}, {"샘","saem","S EH M"},
    {"설","seol","S AH L"}, {"세","se","S EH"},
    {"소","so","S OW"}, {"송","song","S AO NG"},
    {"심","shim","SH IH M"}, {"여","yeo","Y AH"},
    {"옥","ok","OW K"}, {"의","eui","UH IY"},
    {"임","im","IH M"},
    {"자","ja","JH AA"}, {"장","jang","JH AA NG"},
    {"전","jeon","JH AH N"}, {"창","chang","CH AA NG"},
    {"천","chun","CH AH N"}, {"초","cho","CH OW"},
    {"한","han","HH AA N"},
    {"헌","hun","HH AH N"}, {"형","hyung","HH Y AH NG"},
    {"홍","hong","HH AO NG"}, {"후","hoo","HH UW"}
};
/* Exact whole given names: English adaptations or English names written in
 * Hangul. Eugene is also an attested professional spelling of 유진:
 * https://tv.apple.com/us/person/yoo-jin/umc.cpc.38joppanwa9jfi60fe6rr4x8r
 */
static const struct english_entry english_given_names[] = {
    {"가브리엘","Gabriel","G EY B R IY AH L"},
    {"가브리엘라","Gabriella","G AE B R IY EH L AH"},
    {"가빈","Gavin","G AE V IH N"},
    {"개리","Gary","G EH R IY"},
    {"개브리엘","Gabriel","G EY B R IY AH L"},
    {"게리","Gary","G EH R IY"},
    {"게빈","Gavin","G AE V IH N"},
    {"골디","Goldie","G OW L D IY"},
    {"그랜트","Grant","G R AE N T"},
    {"그레고리","Gregory","G R EH G ER IY"},
    {"그레그","Greg","G R EH G"},
    {"그레이스","Grace","G R EY S"},
    {"그레이슨","Grayson","G R EY S AH N"},
    {"그레이엄","Graham","G R AE M"},
    {"그렉","Greg","G R EH G"},
    {"글렌","Glenn","G L EH N"},
    {"나오미","Naomi","N EY OW M IY"},
    {"나탈리","Natalie","N AE T AH L IY"},
    {"나탈리아","Natalia","N AH T AA L Y AH"},
    {"낸시","Nancy","N AE N S IY"},
    {"너새니얼","Nathaniel","N AH TH AE N Y AH L"},
    {"네이서니얼","Nathaniel","N AH TH AE N Y AH L"},
    {"네이선","Nathan","N EY TH AH N"},
    {"네이트","Nate","N EY T"},
    {"넬리","Nellie","N EH L IY"},
    {"넬슨","Nelson","N EH L S AH N"},
    {"노라","Nora","N AO R AH"},
    {"노먼","Norman","N AO R M AH N"},
    {"노아","Noah","N OW AH"},
    {"노엘","Noel","N OW EH L"},
    {"노엘라","Noella","N OW EH L AH"},
    {"노튼","Norton","N AO R T AH N"},
    {"니나","Nina","N IY N AH"},
    {"니컬러스","Nicholas","N IH K AH L AH S"},
    {"니콜","Nicole","N IH K OW L"},
    {"니콜라","Nicola","N IH K AH L AH"},
    {"니키","Nikki","N IH K IY"},
    {"다니엘","Daniel","D AE N Y AH L"},
    {"다니엘라","Daniela","D AE N IY EH L AH"},
    {"다리아","Daria","D AA R IY AH"},
    {"다이애나","Diana","D AY AE N AH"},
    {"다이앤","Diane","D AY AE N"},
    {"다코타","Dakota","D AH K OW T AH"},
    {"다프네","Daphne","D AE F N IY"},
    {"달라스","Dallas","D AE L AH S"},
    {"달리아","Dahlia","D AA L Y AH"},
    {"대니","Danny","D AE N IY"},
    {"대니얼","Daniel","D AE N Y AH L"},
    {"대니엘","Daniel","D AE N Y AH L"},
    {"대럴","Daryl","D EH R AH L"},
    {"대프니","Daphne","D AE F N IY"},
    {"댈러스","Dallas","D AE L AH S"},
    {"더그","Doug","D AH G"},
    {"더글러스","Douglas","D AH G L AH S"},
    {"데니스","Dennis","D EH N IH S"},
    {"데니즈","Denise","D AH N IY Z"},
    {"데렉","Derek","D EH R IH K"},
    {"데릭","Derek","D EH R IH K"},
    {"데릴","Daryl","D EH R AH L"},
    {"데릴라","Delilah","D IH L AY L AH"},
    {"데미","Demi","D EH M IY"},
    {"데미언","Damian","D EY M IY AH N"},
    {"데번","Devin","D EH V IH N"},
    {"데빈","Devin","D EH V IH N"},
    {"데이먼","Damon","D EY M AH N"},
    {"데이미언","Damian","D EY M IY AH N"},
    {"데이브","Dave","D EY V"},
    {"데이비드","David","D EY V IH D"},
    {"데이지","Daisy","D EY Z IY"},
    {"델라","Della","D EH L AH"},
    {"델라일라","Delilah","D IH L AY L AH"},
    {"도나","Donna","D AA N AH"},
    {"도널드","Donald","D AA N AH L D"},
    {"도로시","Dorothy","D AO R AH TH IY"},
    {"도미닉","Dominic","D AA M IH N IH K"},
    {"돌리","Dolly","D AA L IY"},
    {"드레이크","Drake","D R EY K"},
    {"드루","Drew","D R UW"},
    {"드류","Drew","D R UW"},
    {"딜란","Dylan","D IH L AH N"},
    {"딜런","Dylan","D IH L AH N"},
    {"라나","Lana","L AA N AH"},
    {"라라","Lara","L AA R AH"},
    {"라이언","Ryan","R AY AH N"},
    {"라일리","Riley","R AY L IY"},
    {"란던","Landon","L AE N D AH N"},
    {"랜던","Landon","L AE N D AH N"},
    {"랜들","Randall","R AE N D AH L"},
    {"랜디","Randy","R AE N D IY"},
    {"러셀","Russell","R AH S AH L"},
    {"레나","Lena","L IY N AH"},
    {"레너드","Leonard","L EH N ER D"},
    {"레녹스","Lennox","L EH N AH K S"},
    {"레미","Remy","R EH M IY"},
    {"레베카","Rebecca","R IH B EH K AH"},
    {"레슬리","Leslie","L EH S L IY"},
    {"레아","Leah","L IY AH"},
    {"레오","Leo","L IY OW"},
    {"레오나르도","Leonardo","L IY AH N AA R D OW"},
    {"레이","Ray","R EY"},
    {"레이나","Reina","R EY N AH"},
    {"레이먼드","Raymond","R EY M AH N D"},
    {"레이첼","Rachel","R EY CH AH L"},
    {"레일라","Layla","L EY L AH"},
    {"레지","Reggie","R EH JH IY"},
    {"레지널드","Reginald","R EH JH AH N AH L D"},
    {"렉스","Rex","R EH K S"},
    {"로건","Logan","L OW G AH N"},
    {"로나","Rona","R OW N AH"},
    {"로넌","Ronan","R OW N AH N"},
    {"로라","Laura","L AO R AH"},
    {"로런","Lauren","L AO R AH N"},
    {"로렌","Lauren","L AO R AH N"},
    {"로렌스","Lawrence","L AO R AH N S"},
    {"로렐","Laurel","L AO R AH L"},
    {"로렐라이","Lorelai","L AO R AH L AY"},
    {"로리","Lori","L AO R IY"},
    {"로버트","Robert","R AA B ER T"},
    {"로빈","Robin","R AA B IH N"},
    {"로언","Rowan","R OW AH N"},
    {"로완","Rowan","R OW AH N"},
    {"로웰","Lowell","L OW AH L"},
    {"로이","Roy","R OY"},
    {"로저","Roger","R AA JH ER"},
    {"로제","Rosé","R OW Z EY"},
    {"로즈","Rose","R OW Z"},
    {"로즈메리","Rosemary","R OW Z M EH R IY"},
    {"로지","Rosie","R OW Z IY"},
    {"롤라","Lola","L OW L AH"},
    {"루나","Luna","L UW N AH"},
    {"루비","Ruby","R UW B IY"},
    {"루스","Ruth","R UW TH"},
    {"루시","Lucy","L UW S IY"},
    {"루엘라","Louella","L UW EH L AH"},
    {"루이","Louis","L UW IY"},
    {"루이스","Louis","L UW IH S"},
    {"루이즈","Louise","L UW IY Z"},
    {"루카","Luca","L UW K AH"},
    {"루카스","Lucas","L UW K AH S"},
    {"루크","Luke","L UW K"},
    {"리나","Lina","L IY N AH"},
    {"리넷","Lynette","L IH N EH T"},
    {"리버","River","R IH V ER"},
    {"리비","Libby","L IH B IY"},
    {"리사","Lisa","L IY S AH"},
    {"리아","Lia","L IY AH"},
    {"리안","Lian","L IY AH N"},
    {"리암","Liam","L IY AH M"},
    {"리엄","Liam","L IY AH M"},
    {"리즈","Liz","L IH Z"},
    {"리지","Lizzie","L IH Z IY"},
    {"리처드","Richard","R IH CH ER D"},
    {"리키","Ricky","R IH K IY"},
    {"린다","Linda","L IH N D AH"},
    {"린지","Lindsay","L IH N Z IY"},
    {"릴리","Lily","L IH L IY"},
    {"릴리안","Lillian","L IH L IY AH N"},
    {"릴리언","Lillian","L IH L IY AH N"},
    {"마가렛","Margaret","M AA R G ER AH T"},
    {"마거릿","Margaret","M AA R G ER AH T"},
    {"마르타","Martha","M AA R TH AH"},
    {"마리","Marie","M AH R IY"},
    {"마리나","Marina","M ER IY N AH"},
    {"마리벨","Maribel","M EH R IH B EH L"},
    {"마리사","Marissa","M ER IH S AH"},
    {"마리아","Maria","M AH R IY AH"},
    {"마리안","Marianne","M EH R IY AE N"},
    {"마리앤","Marianne","M EH R IY AE N"},
    {"마릴린","Marilyn","M EH R AH L AH N"},
    {"마빈","Marvin","M AA R V IH N"},
    {"마사","Martha","M AA R TH AH"},
    {"마야","Maya","M AY AH"},
    {"마이클","Michael","M AY K AH L"},
    {"마일로","Milo","M AY L OW"},
    {"마일리","Miley","M AY L IY"},
    {"마일스","Miles","M AY L Z"},
    {"마일즈","Miles","M AY L Z"},
    {"마커스","Marcus","M AA R K AH S"},
    {"마크","Mark","M AA R K"},
    {"마틴","Martin","M AA R T AH N"},
    {"말콤","Malcolm","M AE L K AH M"},
    {"매기","Maggie","M AE G IY"},
    {"매들레인","Madeleine","M AE D AH L EH N"},
    {"매들린","Madeline","M AE D AH L AH N"},
    {"매디슨","Madison","M AE D AH S AH N"},
    {"매버릭","Maverick","M AE V ER IH K"},
    {"매슈","Matthew","M AE TH Y UW"},
    {"매켄나","Mckenna","M AH K EH N AH"},
    {"매켄지","Mackenzie","M AH K EH N Z IY"},
    {"매튜","Matthew","M AE TH Y UW"},
    {"머라이어","Mariah","M ER AY AH"},
    {"메간","Megan","M EH G AH N"},
    {"메건","Megan","M EH G AH N"},
    {"메러디스","Meredith","M EH R AH D IH TH"},
    {"메리","Mary","M EH R IY"},
    {"메이","May","M EY"},
    {"메이브","Maeve","M EY V"},
    {"메이슨","Mason","M EY S AH N"},
    {"멜라니","Melanie","M EH L AH N IY"},
    {"멜라니아","Melania","M AH L AA N IY AH"},
    {"멜리사","Melissa","M AH L IH S AH"},
    {"모건","Morgan","M AO R G AH N"},
    {"모니카","Monica","M AA N IH K AH"},
    {"몰리","Molly","M AA L IY"},
    {"미나","Mina","M IY N AH"},
    {"미라","Mira","M IY R AH"},
    {"미란다","Miranda","M ER AE N D AH"},
    {"미셸","Michelle","M IH SH EH L"},
    {"미아","Mia","M IY AH"},
    {"미첼","Mitchell","M IH CH AH L"},
    {"미카","Micah","M AY K AH"},
    {"미키","Mickey","M IH K IY"},
    {"민디","Mindy","M IH N D IY"},
    {"밀라","Mila","M IY L AH"},
    {"밀리","Millie","M IH L IY"},
    {"바네사","Vanessa","V AH N EH S AH"},
    {"바바라","Barbara","B AA R B ER AH"},
    {"바버라","Barbara","B AA R B ER AH"},
    {"바비","Bobby","B AA B IY"},
    {"발레리","Valerie","V AE L ER IY"},
    {"발렌티나","Valentina","V AE L AH N T IY N AH"},
    {"버나드","Bernard","B ER N AA R D"},
    {"버네사","Vanessa","V AH N EH S AH"},
    {"버지니아","Virginia","V ER JH IH N Y AH"},
    {"베넷","Bennett","B EH N IH T"},
    {"베로니카","Veronica","V ER AA N IH K AH"},
    {"베서니","Bethany","B EH TH AH N IY"},
    {"베스","Beth","B EH TH"},
    {"베키","Becky","B EH K IY"},
    {"베티","Betty","B EH T IY"},
    {"벤자민","Benjamin","B EH N JH AH M AH N"},
    {"벤저민","Benjamin","B EH N JH AH M AH N"},
    {"벨라","Bella","B EH L AH"},
    {"브라이스","Bryce","B R AY S"},
    {"브라이언","Brian","B R AY AH N"},
    {"브라이언트","Bryant","B R AY AH N T"},
    {"브래드","Brad","B R AE D"},
    {"브래들리","Bradley","B R AE D L IY"},
    {"브랜던","Brandon","B R AE N D AH N"},
    {"브레트","Brett","B R EH T"},
    {"브렌다","Brenda","B R EH N D AH"},
    {"브렌던","Brendan","B R EH N D AH N"},
    {"브렌든","Brendan","B R EH N D AH N"},
    {"브렛","Brett","B R EH T"},
    {"브루스","Bruce","B R UW S"},
    {"브루클린","Brooklyn","B R UH K L IH N"},
    {"브룩","Brooke","B R UH K"},
    {"브리아나","Brianna","B R IY AE N AH"},
    {"브리짓","Bridget","B R IH JH IH T"},
    {"브리태니","Brittany","B R IH T AH N IY"},
    {"브리트니","Britney","B R IH T N IY"},
    {"블레이크","Blake","B L EY K"},
    {"비비안","Vivian","V IH V IY AH N"},
    {"비앙카","Bianca","B IY AA NG K AH"},
    {"빅터","Victor","V IH K T ER"},
    {"빅토리아","Victoria","V IH K T AO R IY AH"},
    {"빌리","Billy","B IH L IY"},
    {"사라","Sarah","S EH R AH"},
    {"사만다","Samantha","S AH M AE N TH AH"},
    {"사맨사","Samantha","S AH M AE N TH AH"},
    {"사바나","Savannah","S AH V AE N AH"},
    {"사브리나","Sabrina","S AH B R IY N AH"},
    {"사이먼","Simon","S AY M AH N"},
    {"사일러스","Silas","S AY L AH S"},
    {"산드라","Sandra","S AE N D R AH"},
    {"새뮤얼","Samuel","S AE M Y UW AH L"},
    {"샌드라","Sandra","S AE N D R AH"},
    {"샌디","Sandy","S AE N D IY"},
    {"샘","Sam","S AE M"},
    {"샤넌","Shannon","SH AE N AH N"},
    {"샤론","Sharon","SH AE R AH N"},
    {"샬럿","Charlotte","SH AA R L AH T"},
    {"샬롯","Charlotte","SH AA R L AH T"},
    {"섀넌","Shannon","SH AE N AH N"},
    {"서맨사","Samantha","S AH M AE N TH AH"},
    {"세라","Sarah","S EH R AH"},
    {"세레나","Serena","S ER IY N AH"},
    {"세바스찬","Sebastian","S AH B AE S CH AH N"},
    {"세바스티안","Sebastian","S AH B AE S CH AH N"},
    {"세스","Seth","S EH TH"},
    {"세실리","Cecily","S EH S AH L IY"},
    {"세실리아","Cecilia","S AH S IY L Y AH"},
    {"셀레나","Selena","S AH L IY N AH"},
    {"셀레스트","Celeste","S AH L EH S T"},
    {"셀린","Celine","S AH L IY N"},
    {"셀린느","Celine","S AH L IY N"},
    {"셰리든","Sheridan","SH EH R IH D AH N"},
    {"셰릴","Cheryl","SH EH R AH L"},
    {"셰인","Shane","SH EY N"},
    {"셸리","Shelley","SH EH L IY"},
    {"소피","Sophie","S OW F IY"},
    {"소피아","Sophia","S OW F IY AH"},
    {"솔로몬","Solomon","S AA L AH M AH N"},
    {"수잔","Susan","S UW Z AH N"},
    {"스칼렛","Scarlett","S K AA R L AH T"},
    {"스코트","Scott","S K AA T"},
    {"스콧","Scott","S K AA T"},
    {"스탠","Stan","S T AE N"},
    {"스탠리","Stanley","S T AE N L IY"},
    {"스테파니","Stephanie","S T EH F AH N IY"},
    {"스텔라","Stella","S T EH L AH"},
    {"스튜어트","Stuart","S T UW ER T"},
    {"스티브","Steve","S T IY V"},
    {"스티븐","Stephen","S T IY V AH N"},
    {"스펜서","Spencer","S P EH N S ER"},
    {"시드니","Sydney","S IH D N IY"},
    {"시몬","Simone","S IH M OW N"},
    {"시애나","Sienna","S IY EH N AH"},
    {"시어도어","Theodore","TH IY AH D AO R"},
    {"시에나","Sienna","S IY EH N AH"},
    {"시에라","Sierra","S IY EH R AH"},
    {"아더","Arthur","AA R TH ER"},
    {"아델","Adele","AH D EH L"},
    {"아리아","Aria","AA R IY AH"},
    {"아리아나","Ariana","AA R IY AA N AH"},
    {"아리엘","Ariel","AE R IY AH L"},
    {"아만다","Amanda","AH M AE N D AH"},
    {"아멜리아","Amelia","AH M IY L Y AH"},
    {"아벨","Abel","EY B AH L"},
    {"아브라함","Abraham","EY B R AH HH AE M"},
    {"아서","Arthur","AA R TH ER"},
    {"아이리스","Iris","AY R IH S"},
    {"아이비","Ivy","AY V IY"},
    {"아이작","Isaac","AY Z AH K"},
    {"아일라","Isla","AY L AH"},
    {"아처","Archer","AA R CH ER"},
    {"아치","Archie","AA R CH IY"},
    {"안나","Anna","AE N AH"},
    {"안젤라","Angela","AE N JH AH L AH"},
    {"안젤리나","Angelina","AE N JH AH L IY N AH"},
    {"안토니","Anthony","AE N T AH N IY"},
    {"알렉산더","Alexander","AE L AH G Z AE N D ER"},
    {"알렉산드라","Alexandra","AE L AH G Z AE N D R AH"},
    {"알렉스","Alex","AE L IH K S"},
    {"알리사","Alyssa","AH L IH S AH"},
    {"알리시아","Alicia","AH L IH SH AH"},
    {"알버트","Albert","AE L B ER T"},
    {"알프레드","Alfred","AE L F R AH D"},
    {"애나","Anna","AE N AH"},
    {"애나벨","Annabel","AE N AH B EH L"},
    {"애덤","Adam","AE D AH M"},
    {"애드리언","Adrian","EY D R IY AH N"},
    {"애디슨","Addison","AE D AH S AH N"},
    {"애런","Aaron","EH R AH N"},
    {"애리얼","Ariel","AE R IY AH L"},
    {"애비","Abby","AE B IY"},
    {"애비게일","Abigail","AE B AH G EY L"},
    {"애쉴리","Ashley","AE SH L IY"},
    {"애슐리","Ashley","AE SH L IY"},
    {"앤드루","Andrew","AE N D R UW"},
    {"앤드류","Andrew","AE N D R UW"},
    {"앤디","Andy","AE N D IY"},
    {"앤서니","Anthony","AE N TH AH N IY"},
    {"앤절라","Angela","AE N JH AH L AH"},
    {"앤젤리나","Angelina","AE N JH AH L IY N AH"},
    {"앤지","Angie","AE N JH IY"},
    {"앤토니","Anthony","AE N T AH N IY"},
    {"앨런","Alan","AE L AH N"},
    {"앨리","Ally","AE L IY"},
    {"앨리샤","Alicia","AH L IH SH AH"},
    {"앨리스","Alice","AE L AH S"},
    {"앨리슨","Allison","AE L IH S AH N"},
    {"앨버트","Albert","AE L B ER T"},
    {"앨프리드","Alfred","AE L F R AH D"},
    {"에단","Ethan","IY TH AH N"},
    {"에덴","Eden","IY D AH N"},
    {"에드먼드","Edmund","EH D M AH N D"},
    {"에드워드","Edward","EH D W ER D"},
    {"에드윈","Edwin","EH D W IH N"},
    {"에디","Eddie","EH D IY"},
    {"에디스","Edith","IY D IH TH"},
    {"에런","Aaron","EH R AH N"},
    {"에리카","Erica","EH R IH K AH"},
    {"에릭","Eric","EH R IH K"},
    {"에린","Erin","EH R IH N"},
    {"에밀리","Emily","EH M AH L IY"},
    {"에바","Eva","IY V AH"},
    {"에반","Evan","EH V AH N"},
    {"에번","Evan","EH V AH N"},
    {"에벌리","Everly","EH V ER L IY"},
    {"에벌린","Evelyn","EH V AH L IH N"},
    {"에블린","Evelyn","EH V AH L IH N"},
    {"에슐리","Ashley","AE SH L IY"},
    {"에스더","Esther","EH S T ER"},
    {"에스델","Estelle","EH S T EH L"},
    {"에스텔","Estelle","EH S T EH L"},
    {"에이단","Aidan","EY D AH N"},
    {"에이던","Aidan","EY D AH N"},
    {"에이드리언","Adrian","EY D R IY AH N"},
    {"에이든","Aiden","EY D AH N"},
    {"에이미","Amy","EY M IY"},
    {"에이바","Ava","EY V AH"},
    {"에이버리","Avery","EY V ER IY"},
    {"에이프릴","April","EY P R AH L"},
    {"에즈라","Ezra","EH Z R AH"},
    {"엘라","Ella","EH L AH"},
    {"엘라이","Eli","IY L AY"},
    {"엘레나","Elena","EH L EY N AH"},
    {"엘리","Ellie","EH L IY"},
    {"엘리너","Eleanor","EH L AH N AO R"},
    {"엘리노어","Eleanor","EH L AH N AO R"},
    {"엘리사","Elisa","EH L IY S AH"},
    {"엘리스","Elise","EH L IY S"},
    {"엘리야","Elijah","IH L AY JH AH"},
    {"엘리자","Eliza","IH L AY Z AH"},
    {"엘리자베스","Elizabeth","IH L IH Z AH B AH TH"},
    {"엘리즈","Elise","EH L IY S"},
    {"엘사","Elsa","EH L S AH"},
    {"엘시","Elsie","EH L S IY"},
    {"엠마","Emma","EH M AH"},
    {"오드리","Audrey","AO D R IY"},
    {"오로라","Aurora","ER AO R AH"},
    {"오브리","Aubrey","AO B R IY"},
    {"오스카","Oscar","AA S K ER"},
    {"오스틴","Austin","AO S T IH N"},
    {"오언","Owen","OW AH N"},
    {"오웬","Owen","OW AH N"},
    {"오텀","Autumn","AO T AH M"},
    {"올리버","Oliver","AA L AH V ER"},
    {"올리비아","Olivia","AH L IH V IY AH"},
    {"와이어트","Wyatt","W AY AH T"},
    {"워런","Warren","W AO R AH N"},
    {"월터","Walter","W AO L T ER"},
    {"웨슬리","Wesley","W EH S L IY"},
    {"웨인","Wayne","W EY N"},
    {"웬디","Wendy","W EH N D IY"},
    {"윈스턴","Winston","W IH N S T AH N"},
    {"윌로","Willow","W IH L OW"},
    {"윌로우","Willow","W IH L OW"},
    {"윌리엄","William","W IH L Y AH M"},
    {"유나","Yuna","Y UW N AH"},
    {"유진","Eugene","Y UW JH IY N"},
    {"이반","Ivan","AY V AH N"},
    {"이사벨","Isabel","IH Z AH B EH L"},
    {"이사벨라","Isabella","IH Z AH B EH L AH"},
    {"이사야","Isaiah","AY Z EY AH"},
    {"이선","Ethan","IY TH AH N"},
    {"이안","Ian","IY AH N"},
    {"이언","Ian","IY AH N"},
    {"이제키얼","Ezekiel","IH Z IY K IY AH L"},
    {"일라이","Eli","IY L AY"},
    {"일라이저","Elijah","IH L AY JH AH"},
    {"자넷","Janet","JH AE N AH T"},
    {"자스민","Jasmine","JH AE Z M AH N"},
    {"재러드","Jared","JH EH R AH D"},
    {"재스민","Jasmine","JH AE Z M AH N"},
    {"재즈민","Jasmine","JH AE Z M AH N"},
    {"재커리","Zachary","Z AE K ER IY"},
    {"재클린","Jacqueline","JH AE K L IH N"},
    {"재키","Jackie","JH AE K IY"},
    {"잭","Jack","JH AE K"},
    {"잭슨","Jackson","JH AE K S AH N"},
    {"잭커리","Zachary","Z AE K ER IY"},
    {"저드","Judd","JH AH D"},
    {"저스틴","Justin","JH AH S T AH N"},
    {"제나","Jenna","JH EH N AH"},
    {"제넷","Janet","JH AE N AH T"},
    {"제니","Jennie","JH EH N IY"},
    {"제니스","Janice","JH AE N IH S"},
    {"제니트","Jeanette","JH AH N EH T"},
    {"제니퍼","Jennifer","JH EH N AH F ER"},
    {"제닌","Janine","JH AH N IY N"},
    {"제러드","Jared","JH EH R AH D"},
    {"제러미","Jeremy","JH EH R AH M IY"},
    {"제럴드","Gerald","JH EH R AH L D"},
    {"제롬","Jerome","JH ER OW M"},
    {"제리","Jerry","JH EH R IY"},
    {"제스","Jess","JH EH S"},
    {"제시카","Jessica","JH EH S IH K AH"},
    {"제이","Jay","JH EY"},
    {"제이드","Jade","JH EY D"},
    {"제이든","Jayden","JH EY D AH N"},
    {"제이슨","Jason","JH EY S AH N"},
    {"제이콥","Jacob","JH EY K AH B"},
    {"제인","Jane","JH EY N"},
    {"제임스","James","JH EY M Z"},
    {"제프","Jeff","JH EH F"},
    {"제프리","Jeffrey","JH EH F R IY"},
    {"젠슨","Jensen","JH EH N S AH N"},
    {"조너선","Jonathan","JH AA N AH TH AH N"},
    {"조니","Johnny","JH AA N IY"},
    {"조던","Jordan","JH AO R D AH N"},
    {"조디","Jody","JH OW D IY"},
    {"조세핀","Josephine","JH OW S AH F IY N"},
    {"조셀린","Jocelyn","JH AA S AH L IH N"},
    {"조셉","Joseph","JH OW S AH F"},
    {"조슈아","Joshua","JH AA SH UW AH"},
    {"조슬린","Jocelyn","JH AA S AH L IH N"},
    {"조애나","Joanna","JH OW AE N AH"},
    {"조앤","Joan","JH OW N"},
    {"조앤나","Joanna","JH OW AE N AH"},
    {"조엘","Joel","JH OW AH L"},
    {"조이","Joy","JH OY"},
    {"조지","George","JH AO R JH"},
    {"조지아","Georgia","JH AO R JH AH"},
    {"주니퍼","Juniper","JH UW N AH P ER"},
    {"주디","Judy","JH UW D IY"},
    {"줄리","Julie","JH UW L IY"},
    {"줄리아","Julia","JH UW L IY AH"},
    {"줄리안","Julian","JH UW L IY AH N"},
    {"줄리언","Julian","JH UW L IY AH N"},
    {"줄리엣","Juliet","JH UW L IY EH T"},
    {"지나","Gina","JH IY N AH"},
    {"지넷","Jeanette","JH AH N EH T"},
    {"지니","Jeannie","JH IY N IY"},
    {"지미","Jimmy","JH IH M IY"},
    {"지젤","Giselle","JH IH Z EH L"},
    {"지지","Gigi","JH IY JH IY"},
    {"카롤리나","Carolina","K AE R AH L AY N AH"},
    {"카르멘","Carmen","K AA R M AH N"},
    {"카메론","Cameron","K AE M ER AH N"},
    {"카밀","Camille","K AH M IY L"},
    {"카밀라","Camila","K AH M IY L AH"},
    {"카산드라","Cassandra","K AH S AE N D R AH"},
    {"카이","Kai","K AY"},
    {"카일","Kyle","K AY L"},
    {"카터","Carter","K AA R T ER"},
    {"캐럴","Carol","K AE R AH L"},
    {"캐럴라인","Caroline","K AE R AH L AY N"},
    {"캐롤라인","Caroline","K AE R AH L AY N"},
    {"캐머런","Cameron","K AE M ER AH N"},
    {"캐머론","Cameron","K AE M ER AH N"},
    {"캐서린","Catherine","K AE TH ER IH N"},
    {"커크","Kirk","K ER K"},
    {"커트","Curt","K ER T"},
    {"케네스","Kenneth","K EH N IH TH"},
    {"케니","Kenny","K EH N IY"},
    {"케빈","Kevin","K EH V IH N"},
    {"케이든","Kayden","K EY D AH N"},
    {"케이트","Kate","K EY T"},
    {"케이티","Katie","K EY T IY"},
    {"케일","Kale","K EY L"},
    {"케일럽","Caleb","K EY L AH B"},
    {"코너","Connor","K AA N ER"},
    {"코디","Cody","K OW D IY"},
    {"코리","Corey","K AO R IY"},
    {"콜린","Colin","K AA L IH N"},
    {"콜튼","Colton","K OW L T AH N"},
    {"쿠엔틴","Quentin","K W EH N T IH N"},
    {"쿠퍼","Cooper","K UW P ER"},
    {"퀸틴","Quentin","K W EH N T IH N"},
    {"크레이그","Craig","K R EY G"},
    {"크리스","Chris","K R IH S"},
    {"크리스토퍼","Christopher","K R IH S T AH F ER"},
    {"클라우디아","Claudia","K L AO D IY AH"},
    {"클라이드","Clyde","K L AY D"},
    {"클라크","Clark","K L AA R K"},
    {"클레멘타인","Clementine","K L EH M AH N T AY N"},
    {"클레어","Claire","K L EH R"},
    {"클레이","Clay","K L EY"},
    {"클레이턴","Clayton","K L EY T AH N"},
    {"클로이","Chloe","K L OW IY"},
    {"키건","Keegan","K IY G AH N"},
    {"키라","Kira","K IH R AH"},
    {"키스","Keith","K IY TH"},
    {"키아나","Kiana","K IY AA N AH"},
    {"키아라","Kiara","K IY AA R AH"},
    {"타냐","Tanya","T AA N Y AH"},
    {"타니아","Tania","T AA N Y AH"},
    {"타라","Tara","T EH R AH"},
    {"타이슨","Tyson","T AY S AH N"},
    {"타일러","Tyler","T AY L ER"},
    {"테디","Teddy","T EH D IY"},
    {"테라","Tara","T EH R AH"},
    {"테레사","Teresa","T ER IY S AH"},
    {"테리","Terry","T EH R IY"},
    {"테사","Tessa","T EH S AH"},
    {"테오","Theo","TH IY OW"},
    {"테오도어","Theodore","TH IY AH D AO R"},
    {"테일러","Taylor","T EY L ER"},
    {"토니","Tony","T OW N IY"},
    {"토마스","Thomas","T AA M AH S"},
    {"토머스","Thomas","T AA M AH S"},
    {"토미","Tommy","T AA M IY"},
    {"토비","Toby","T OW B IY"},
    {"토비어스","Tobias","T AH B AY AH S"},
    {"트래비스","Travis","T R AE V IH S"},
    {"트레버","Trevor","T R EH V ER"},
    {"트레이시","Tracy","T R EY S IY"},
    {"트로이","Troy","T R OY"},
    {"트리샤","Trisha","T R IH SH AH"},
    {"트리스탄","Tristan","T R IH S T AH N"},
    {"트리스턴","Tristan","T R IH S T AH N"},
    {"티나","Tina","T IY N AH"},
    {"티파니","Tiffany","T IH F AH N IY"},
    {"파멜라","Pamela","P AE M AH L AH"},
    {"파이퍼","Piper","P AY P ER"},
    {"패트리샤","Patricia","P AH T R IH SH AH"},
    {"패트리시아","Patricia","P AH T R IH SH AH"},
    {"패트릭","Patrick","P AE T R IH K"},
    {"페넬로피","Penelope","P AH N EH L AH P IY"},
    {"페이","Faye","F EY"},
    {"페이스","Faith","F EY TH"},
    {"페이튼","Peyton","P EY T AH N"},
    {"펠리시티","Felicity","F AH L IH S IH T IY"},
    {"펠릭스","Felix","F IY L IH K S"},
    {"폴","Paul","P AO L"},
    {"프란체스카","Francesca","F R AE N CH EH S K AH"},
    {"프랜시스","Francis","F R AE N S IH S"},
    {"프랜시스코","Francisco","F R AE N S IH S K OW"},
    {"프랭크","Frank","F R AE NG K"},
    {"프랭클린","Franklin","F R AE NG K L IH N"},
    {"프레더릭","Frederick","F R EH D ER IH K"},
    {"프레드","Fred","F R EH D"},
    {"프레드릭","Frederick","F R EH D ER IH K"},
    {"프레야","Freya","F R EY AH"},
    {"플로라","Flora","F L AO R AH"},
    {"플로렌스","Florence","F L AO R AH N S"},
    {"피비","Phoebe","F IY B IY"},
    {"피오나","Fiona","F IY OW N AH"},
    {"피터","Peter","P IY T ER"},
    {"필립","Philip","F IH L AH P"},
    {"하나","Hana","HH AA N AH"},
    {"하워드","Howard","HH AW ER D"},
    {"하퍼","Harper","HH AA R P ER"},
    {"한나","Hannah","HH AE N AH"},
    {"할리","Harley","HH AA R L IY"},
    {"해나","Hannah","HH AE N AH"},
    {"해럴드","Harold","HH EH R AH L D"},
    {"해롤드","Harold","HH EH R AH L D"},
    {"해리","Harry","HH EH R IY"},
    {"해리슨","Harrison","HH AE R IH S AH N"},
    {"허드슨","Hudson","HH AH D S AH N"},
    {"헌터","Hunter","HH AH N T ER"},
    {"헤더","Heather","HH EH DH ER"},
    {"헤이즐","Hazel","HH EY Z AH L"},
    {"헤일리","Hailey","HH EY L IY"},
    {"헨리","Henry","HH EH N R IY"},
    {"헬레나","Helena","HH EH L AH N AH"},
    {"헬렌","Helen","HH EH L AH N"},
    {"호프","Hope","HH OW P"},
    {"홀리","Holly","HH AA L IY"},
    {"휘트니","Whitney","W IH T N IY"},
    {"휴고","Hugo","HH Y UW G OW"},
    {"휴버트","Hubert","HH Y UW B ER T"},
    {"필","Feel","F IY L"},

    /* Approximate English equivalents. The comments give example Hanja
     * spellings checked against the project's Sino-Korean reading table.
     * They are examples of readings, not records of individual names. */
    {"가라","Cara","K AA R AH"}, /* 佳羅 */
    {"고라","Cora","K AO R AH"}, /* 高羅 */
    {"기라","Kira","K IH R AH"}, /* 琪羅 */
    {"다나","Dana","D EY N AH"}, /* 多娜 */
    {"다니","Dani","D AE N IY"}, /* 多尼 */
    {"다라","Dara","D EH R AH"}, /* 多羅 */
    {"대나","Dana","D EY N AH"}, /* 大娜 */
    {"도라","Dora","D AO R AH"}, /* 道羅 */
    {"도리","Dory","D AO R IY"}, /* 道利 */
    {"로미","Romy","R OW M IY"}, /* 路美 */
    {"로안","Rowan","R OW AH N"}, /* 路安 */
    {"로한","Rohan","R OW HH AH N"}, /* 路翰 */
    {"마라","Mara","M AA R AH"}, /* 麻羅 */
    {"마린","Marin","M AH R IH N"}, /* 麻璘 */
    {"매이","May","M EY"}, /* 梅伊 */
    {"모나","Mona","M OW N AH"}, /* 慕娜 */
    {"미니","Minnie","M IH N IY"}, /* 美尼 */
    {"민니","Minnie","M IH N IY"}, /* 敏尼 */
    {"민희","Minnie","M IH N IY"}, /* 敏熙 */
    {"배이","Bay","B EY"}, /* 裵伊 */
    {"보니","Bonnie","B AA N IY"}, /* 寶尼 */
    {"비니","Vinnie","V IH N IY"}, /* 妃尼 */
    {"수리","Suri","S UH R IY"}, /* 秀利 */
    {"수시","Siouxsie","S UW Z IY"}, /* 秀詩 */
    {"수안","Sue Ann","S UW AE N"}, /* 秀安 */
    {"수지","Suzie","S UW Z IY"}, /* 秀智 */
    {"시라","Shira","SH IH R AH"}, /* 詩羅 */
    {"시아","Sia","S IY AH"}, /* 詩雅 */
    {"우나","Una","UW N AH"}, /* 宇娜 */
    {"유리","Yuri","Y UH R IY"}, /* 柔利 */
    {"이완","Ewan","Y UW AH N"}, /* 伊完 */
    {"재니","Janie","JH EY N IY"}, /* 才尼 */
    {"재이","Jay","JH EY"}, /* 才伊 */
    {"재인","Jane","JH EY N"}, /* 才仁 */
    {"주니","Junie","JH UW N IY"}, /* 珠尼 */
    {"준이","Junie","JH UW N IY"}, /* 俊伊 */
    {"지아","Gia","JH IY AH"}, /* 智雅 */
    {"지오","Gio","JH IY OW"}, /* 智悟 */
    {"타미","Tammy","T AE M IY"}, /* 他美 */
    {"하니","Honey","HH AH N IY"}, /* 夏尼 */

    /* Close sound matches. Hanja examples verified against xbranah.csv. */
    {"재미","Jamie","JH EY M IY"}, /* 才美 */
    {"제미","Jamie","JH EY M IY"}, /* 濟美 */
    {"애니","Annie","AE N IY"}, /* 愛尼 */
    {"개일","Gail","G EY L"}, /* 開逸 */
    {"래이","Ray","R EY"}, /* 來伊 */
    {"래인","Rain","R EY N"}, /* 來仁 */
    {"래니","Rainey","R EY N IY"}, /* 來尼 */
    {"매인","Mayne","M EY N"}, /* 梅仁 */
    {"배일","Bale","B EY L"}, /* 培逸 */
    {"재안","Jay-Anne","JH EY AE N"}, /* 才安 */
    {"매안","May-Anne","M EY AE N"}, /* 梅安 */
    {"리애나","Lianna","L IY AE N AH"}, /* 利愛娜 */
    {"리아나","Liana","L IY AA N AH"}, /* 利雅娜 */
    {"리아라","Liara","L IY AA R AH"}, /* 利雅羅 */
    {"리니","Leenie","L IY N IY"}, /* 利尼 */
    {"도니","Donnie","D AA N IY"}, /* 道尼 */
    {"도리안","Dorian","D AO R IY AH N"}, /* 道利安 */
    {"로니","Ronnie","R AA N IY"}, /* 路尼 */
    {"로비","Robbie","R AA B IY"}, /* 路妃 */
    {"란나","Lanna","L AA N AH"}, /* 蘭娜 */
    {"라니아","Rania","R AA N IY AH"}, /* 羅尼雅 */
    {"보비","Bobby","B AA B IY"}, /* 寶妃 */
    {"이안나","Ianna","IY AA N AH"}, /* 伊安娜 */
    {"제이니","Janie","JH EY N IY"}, /* 濟伊尼 */
    {"진니","Ginny","JH IH N IY"}, /* 眞尼 */
    /* Further English sound matches with verified Hanja readings.
     * English pronunciation reference: https://github.com/cmusphinx/cmudict
     */
    {"가야","Gaia","G AY AH"}, /* 佳夜 */
    {"가인","Gaine","G EY N"}, /* 佳仁 */
    {"대린","Darrin","D AE R IH N"}, /* 大璘 */
    {"도란","Doran","D AO R AE N"}, /* 道蘭 */
    {"도린","Doreen","D AO R IY N"}, /* 道璘 */
    {"라니","Rani","R AA N IY"}, /* 羅尼 */
    {"라미","Rami","R AA M IY"}, /* 羅美 */
    {"라민","Ramin","R AA M IH N"}, /* 羅敏 */
    {"라야","Raya","R AY AH"}, /* 羅夜 */
    {"래나","Raina","R EY N AH"}, /* 來娜 */
    {"리안나","Rianna","R IY AE N AH"}, /* 利安娜 */
    {"마니","Mani","M AA N IY"}, /* 麻尼 */
    {"마이라","Myra","M AY R AH"}, /* 麻伊羅 */
    {"모리나","Morina","M AO R IY N AH"}, /* 慕利娜 */
    {"사나","Sana","S AA N AH"}, /* 思娜 */
    {"사니","Sani","S AA N IY"}, /* 思尼 */
    {"세니","Seni","S EH N IY"}, /* 世尼 */
    {"수나","Suna","S UW N AH"}, /* 秀娜 */
    {"시니","Sini","S IH N IY"}, /* 詩尼 */
    {"시리","Siri","S IH R IY"}, /* 詩利 */
    {"시아나","Siana","S IY AA N AH"}, /* 詩雅娜 */
    {"아나","Ana","AA N AH"}, /* 雅娜 */
    {"아니나","Anina","AA N IY N AH"}, /* 雅尼娜 */
    {"아리","Ari","AA R IY"}, /* 雅利 */
    {"아리나","Arina","AA R IY N AH"}, /* 雅利娜 */
    {"애리","Ari","AE R IY"}, /* 愛利 */
    {"제라","Jera","JH EH R AH"}, /* 濟羅 */
    {"제리나","Jerina","JH EH R IY N AH"}, /* 濟利娜 */
    {"제시","Jessie","JH EH S IY"}, /* 濟詩 */
    {"조리","Jory","JH AO R IY"}, /* 祚利 */
    {"조안","Joan","JH OW N"}, /* 祚安 */
    {"토나","Tona","T OW N AH"}, /* 土娜 */
    {"토리","Tori","T AO R IY"}, /* 土利 */
    /* Further close matches with checked Hanja examples. Loreen is attested
     * at https://www.youtube.com/watch?v=kJPrPXbJ52M (Eurovision).
     * English variants and pronunciations: https://github.com/cmusphinx/cmudict
     */
    {"가리나","Karina","K AA R IY N AH"}, /* 佳利娜 */
    {"가린아","Karina","K AA R IY N AH"}, /* 佳璘雅 */
    {"고리나","Corina","K AO R IY N AH"}, /* 高利娜 */
    {"고리아","Coria","K AO R IY AH"}, /* 高利雅 */
    {"나리나","Narina","N AA R IY N AH"}, /* 娜利娜 */
    {"나린","Nareen","N AA R IY N"}, /* 娜璘 */
    {"다린","Darrin","D AE R IH N"}, /* 多璘 */
    {"달라","Darla","D AA R L AH"}, /* 達羅 */
    {"달리","Darlie","D AA R L IY"}, /* 達利 */
    {"달린","Darlene","D AA R L IY N"}, /* 達璘 */
    {"도리나","Dorina","D AO R IY N AH"}, /* 道利娜 */
    {"도리아","Doria","D AO R IY AH"}, /* 道利雅 */
    {"도린아","Dorina","D AO R IY N AH"}, /* 道璘雅 */
    {"라리나","Larina","L AA R IY N AH"}, /* 羅利娜 */
    {"라린","Lareen","L AA R IY N"}, /* 羅璘 */
    {"로란","Rolan","R OW L AH N"}, /* 路蘭 */
    {"로리나","Lorina","L AO R IY N AH"}, /* 路利娜 */
    {"로리아","Loria","L AO R IY AH"}, /* 路利雅 */
    {"로리안","Lorian","L AO R IY AH N"}, /* 路利安 */
    {"로린","Loreen","L AO R IY N"}, /* 路璘 */
    {"모리니","Maurine","M AO R IY N IY"}, /* 慕利尼 */
    {"모린","Maureen","M AO R IY N"}, /* 慕璘 */
    {"사리나","Sarina","S AH R IY N AH"}, /* 思利娜 */
    {"세리나","Serena","S ER IY N AH"}, /* 世利娜 */
    {"세린","Serene","S AH R IY N"}, /* 世璘 */
    {"수린","Sureen","S UW R IY N"}, /* 秀璘 */
    {"시린","Shireen","SH IH R IY N"}, /* 詩璘 */
    {"유리나","Yurina","Y UW R IY N AH"}, /* 柔利娜 */
    {"제린","Jerine","JH EH R IY N"}, /* 濟璘 */
    {"해리나","Harina","HH EH R IY N AH"}, /* 海利娜 */
    /* Further English given names with verified example Hanja readings.
     * English pronunciation reference: https://github.com/cmusphinx/cmudict
     */
    {"가라나","Carana","K AA R AA N AH"}, /* 佳羅娜 */
    {"가리안","Karian","K AA R IY AH N"}, /* 佳利安 */
    {"가밀라","Camilla","K AH M IH L AH"}, /* 佳密羅 */
    {"가이라","Kyra","K AY R AH"}, /* 佳伊羅 */
    {"가일라","Kyla","K AY L AH"}, /* 佳逸羅 */
    {"가일리","Kylie","K AY L IY"}, /* 佳逸利 */
    {"갈리나","Galina","G AH L IY N AH"}, /* 葛利娜 */
    {"갈리아","Galia","G AA L IY AH"}, /* 葛利雅 */
    {"개이","Kay","K EY"}, /* 開伊 */
    {"개이나","Kayna","K EY N AH"}, /* 開伊娜 */
    {"고리아나","Coriana","K AO R IY AA N AH"}, /* 高利雅娜 */
    {"나리사","Narissa","N AH R IH S AH"}, /* 娜利思 */
    {"나이라","Naira","N AY R AH"}, /* 娜伊羅 */
    {"나이아","Naia","N AY AH"}, /* 娜伊雅 */
    {"나일라","Nyla","N AY L AH"}, /* 娜一羅 */
    {"노린","Noreen","N ER IY N"}, /* 努璘 */
    {"니라","Neera","N IY R AH"}, /* 尼羅 */
    {"니아","Nia","N IY AH"}, /* 尼雅 */
    {"다니아","Dania","D AE N IY AH"}, /* 多尼雅 */
    {"다리나","Darina","D AA R IY N AH"}, /* 多利娜 */
    {"다리안","Darian","D EH R IY AH N"}, /* 多利安 */
    {"대이나","Dana","D EY N AH"}, /* 大伊娜 */
    {"도리아나","Doriana","D AO R IY AA N AH"}, /* 道利雅娜 */
    {"로리아나","Loriana","L AO R IY AA N AH"}, /* 路利雅娜 */
    {"로리애나","Lorianna","L AO R IY AE N AH"}, /* 路利愛娜 */
    {"로아나","Roana","R OW AA N AH"}, /* 路雅娜 */
    {"로안나","Roanna","R OW AE N AH"}, /* 路安娜 */
    {"루니","Rooney","R UW N IY"}, /* 樓尼 */
    {"루시아","Lucia","L UW S IY AH"}, /* 樓詩雅 */
    {"루시아나","Luciana","L UW S IY AA N AH"}, /* 樓詩雅娜 */
    {"루시안","Lucian","L UW S IY AH N"}, /* 樓詩安 */
    {"루안","Luan","L UW AE N"}, /* 樓安 */
    {"루안나","Luanna","L UW AE N AH"}, /* 樓安娜 */
    {"루이사","Louisa","L UW IY Z AH"}, /* 樓伊思 */
    {"루이자","Louisa","L UW IY Z AH"}, /* 樓伊子 */
    {"리마","Lima","L IY M AH"}, /* 利麻 */
    {"리사나","Lisanna","L IY S AE N AH"}, /* 利思娜 */
    {"리사마리","Lisa Marie","L IY S AH M AH R IY"}, /* 利思麻利 */
    {"리오나","Leona","L IY OW N AH"}, /* 利悟娜 */
    {"리온","Leon","L IY AA N"}, /* 利溫 */
    {"마라나","Marana","M AA R AA N AH"}, /* 麻羅娜 */
    {"마리아나","Mariana","M EH R IY AA N AH"}, /* 麻利雅娜 */
    {"마리안나","Marianna","M EH R IY AE N AH"}, /* 麻利安娜 */
    {"마리오","Mario","M AA R IY OW"}, /* 麻利悟 */
    {"마이아","Maia","M AY AH"}, /* 麻伊雅 */
    {"모이라","Moira","M OY R AH"}, /* 慕伊羅 */
    {"미라나","Mirana","M IY R AA N AH"}, /* 美羅娜 */
    {"미아나","Miana","M IY AA N AH"}, /* 美雅娜 */
    {"사리사","Sarissa","S AH R IH S AH"}, /* 思利思 */
    {"사리아","Saria","S AA R IY AH"}, /* 思利雅 */
    {"세니아","Senia","S EH N IY AH"}, /* 世尼雅 */
    {"세이라","Sayra","S EY R AH"}, /* 世伊羅 */
    {"소니아","Sonia","S OW N Y AH"}, /* 昭尼雅 */
    {"소리아","Soria","S AO R IY AH"}, /* 昭利雅 */
    {"시마","Sima","S IY M AH"}, /* 詩麻 */
    {"시아라","Ciara","S IY AA R AH"}, /* 詩雅羅 */
    {"시안나","Sianna","S IY AE N AH"}, /* 詩安娜 */
    {"제니아","Jenia","JH EH N IY AH"}, /* 濟尼雅 */
    {"제리안","Jeriann","JH EH R IY AE N"}, /* 濟利安 */
    {"제이나","Jayna","JH EY N AH"}, /* 濟伊娜 */
    {"제이라","Jaira","JH EY R AH"}, /* 濟伊羅 */
    {"제이미","Jamie","JH EY M IY"}, /* 濟伊美 */
    {"조나","Jonah","JH OW N AH"}, /* 祚娜 */
    {"조리아","Joria","JH AO R IY AH"}, /* 祚利雅 */
    {"조리안","Jorian","JH AO R IY AH N"}, /* 祚利安 */
    {"조아나","Joanna","JH OW AE N AH"}, /* 祚雅娜 */
    {"조안나","Joanna","JH OW AE N AH"}, /* 祚安娜 */
    {"조이아","Joya","JH OY AH"}, /* 祚伊雅 */
    {"지니아","Genia","JH IY N IY AH"}, /* 智尼雅 */
    {"지아나","Gianna","JH AA N AH"}, /* 智雅娜 */
    {"지아니","Gianni","JH AA N IY"}, /* 智雅尼 */
    {"타리나","Tarina","T AA R IY N AH"}, /* 他利娜 */
    {"타리아","Taria","T AA R IY AH"}, /* 他利雅 */
    {"타이라","Tyra","T AY R AH"}, /* 他伊羅 */
    {"타일라","Tyla","T AY L AH"}, /* 他逸羅 */
    {"타일리","Tylee","T AY L IY"}, /* 他逸利 */
    {"탈리아","Talia","T AA L Y AH"}, /* 脫利雅 */
    {"태이아","Taya","T EY AH"}, /* 泰伊雅 */
    {"토니아","Tonia","T OW N IY AH"}, /* 土尼雅 */
    {"토리나","Torina","T AO R IY N AH"}, /* 土利娜 */
    {"토리아","Toria","T AO R IY AH"}, /* 土利雅 */
    {"토리안","Torian","T AO R IY AH N"}, /* 土利安 */
};
#endif
