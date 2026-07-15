#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

#define BINURL "gbin.me"
#define USER_AGENT "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"

int main(void) {
    CURL *curl;
    CURLcode res;
    curl_mime *mime;
    curl_mimepart *part;

    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        return EXIT_FAILURE;
    }

    curl = curl_easy_init();
    if (!curl) {
        curl_global_cleanup();
        return EXIT_FAILURE;
    }

    mime = curl_mime_init(curl);
    part = curl_mime_addpart(mime);
    
    curl_mime_name(part, "f");
    
    curl_mime_filename(part, "-");
    
    curl_mime_data_cb(part, -1, (curl_read_callback)fread, NULL, NULL, stdin);

    curl_easy_setopt(curl, CURLOPT_URL, BINURL);
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, USER_AGENT);
    
    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "Failed to create paste: %s\n", curl_easy_strerror(res));
    }

    curl_mime_free(mime);
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return (res == CURLE_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
}
