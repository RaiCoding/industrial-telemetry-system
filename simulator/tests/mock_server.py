from http.server import HTTPServer, BaseHTTPRequestHandler
import time
class MockHandler(BaseHTTPRequestHandler):
    def do_POST(self):
        print("POST Request received.")
        content_length = int(self.headers["Content-Length"])
        body = self.rfile.read(content_length)
        body = body.decode("utf-8")
        print(body)
        time.sleep(6)
        self.send_response(400) #sets the HTTP response status to 200 OK and prepares the response headers
        self.end_headers() #finalizes response headers and sends them
        self.wfile.write(b"Bad Request")

server = HTTPServer(("localhost", 8080), MockHandler)
print("The server is starting on port 8080 and will be continously listening for requests")
server.serve_forever()#with this python occupies a terminal until we stop it so we run the C++ code on a different terminal