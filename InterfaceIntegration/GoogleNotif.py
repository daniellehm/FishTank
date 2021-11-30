# https://www.thepythoncode.com/article/use-gmail-api-in-python
# https://console.cloud.google.com/apis/api/gmail.googleapis.com/overview?project=fishtank-333705
import os
import pickle
# Gmail API utils
from googleapiclient.discovery import build
from google_auth_oauthlib.flow import InstalledAppFlow
from google.auth.transport.requests import Request
# for encoding/decoding messages in base64
import base64
from base64 import urlsafe_b64decode, urlsafe_b64encode
# for dealing with attachement MIME types
from email.mime.text import MIMEText
from email.mime.multipart import MIMEMultipart
from email.mime.image import MIMEImage
from email.mime.audio import MIMEAudio
from email.mime.base import MIMEBase
from mimetypes import guess_type as guess_mime_type

# Request all access (permission to read/send/receive emails, manage the inbox, and more)
SCOPES = ['https://mail.google.com/']
sender_email = 'danni.moussa@gmail.com'

class GmailAlert():
    def __init__(self):
        self.recipient = "danni.moussa@gmail.com"

    def gmail_authenticate(self):
        """Authenticates user or reads existing token

        Returns:
            Emails erver
        """
        creds = None
        # the file token.pickle stores the user's access and refresh tokens, and is
        # created automatically when the authorization flow completes for the first time
        if os.path.exists("token.pickle"):
            with open("token.pickle", "rb") as token:
                creds = pickle.load(token)
        # if there are no (valid) credentials availablle, let the user log in.
        if not creds or not creds.valid:
            if creds and creds.expired and creds.refresh_token:
                creds.refresh(Request())
            else:
                flow = InstalledAppFlow.from_client_secrets_file('credentials.json', SCOPES)
                creds = flow.run_local_server(port=0)
            # save the credentials for the next run
            with open("token.pickle", "wb") as token:
                pickle.dump(creds, token)
        return build('gmail', 'v1', credentials=creds)

    def build_message(self, destination, obj, body, attachments=[]):
        """Construct message

        Accepts
            destination: who is receiving email
            obj: subject of email
            body: body text of email

        Returns:
            Base64 email
        """
        if not attachments: # no attachments given
            message = MIMEText(body)
            message['to'] = destination
            message['from'] = sender_email
            message['subject'] = obj
        else:
            message = MIMEMultipart()
            message['to'] = destination
            message['from'] = sender_email
            message['subject'] = obj
            message.attach(MIMEText(body))
            for filename in attachments:
                add_attachment(message, filename)
        return {'raw': urlsafe_b64encode(message.as_bytes()).decode()}

    def send_message(self, service, obj, body, attachments=[], destination=None, ):
        """Construct message

        Accepts
            destination: who is receiving email
            obj: subject of email
            body: body text of email
        """
        try:
            print("EMAILER: Sending")
            if destination == None:
                return service.users().messages().send(
                    userId="me",
                    body=self.build_message(self.recipient, obj, body, attachments)
                ).execute()
            else:
                return service.users().messages().send(
                    userId="me",
                    body=self.build_message(destination, obj, body, attachments)
                ).execute()  
        except:
            print("EMAILER: Failed")

# Call the API service
if __name__ == '__main__':
    mailer = GmailAlert()
    service = mailer.gmail_authenticate()
    mailer.send_message(service, "FISH ALERT", "Turn on fishtank light")